#include "states/LaunchState.h"

#include <algorithm>
#include <cmath>

#include "core/AssetManager.h"
#include "core/GameStateManager.h"
#include "objects/Booster.h"
#include "objects/ExternalTank.h"
#include "raymath.h"
#include "states/FlightState.h"
#include "systems/AudioManager.h"

namespace
{
using Phase = LaunchSequence::Phase;

// A small Earth, so its curve shows quickly; big enough that its horizon is
// still in view from orbit.
constexpr float kEarthRadius = 12000.0f;
const Color kWhite = {235, 240, 245, 255};
const Color kBlue = {150, 190, 225, 255};
const Color kDawnSky = {118, 158, 205, 255};

// Booster fire, booster smoke, and the steam cloud at ignition.
const ParticleStyle kBoosterFire = {{255, 240, 200, 230}, {255, 110, 20, 0}, 1.7f, 0.7f, 0.18f, 0.32f, 1.5f, true};
const ParticleStyle kBoosterSmoke = {{235, 230, 222, 150}, {170, 165, 160, 0}, 1.8f, 9.0f, 3.0f, 5.0f, 2.0f, false};
const ParticleStyle kSteam = {{245, 245, 245, 170}, {210, 210, 210, 0}, 3.0f, 11.0f, 2.5f, 4.0f, 9.0f, false};
const ParticleStyle kFlash = {{255, 250, 230, 255}, {255, 160, 60, 0}, 2.0f, 6.0f, 0.25f, 0.5f, 6.0f, true};

float SmoothStep(float from, float to, float value)
{
    const float t = Clamp((value - from) / (to - from), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

void DrawCentred(const char* text, int y, int size, Color color)
{
    DrawText(text, (GetScreenWidth() - MeasureText(text, size)) / 2, y, size, color);
}
}  // namespace

LaunchState::LaunchState(GameContext& context)
    : GameState(context)
    , m_shuttle(Assets().GetModel("assets/models/shuttle.glb"), Assets().SoftDot())
    , m_tower({0.0f, 0.0f, -6.2f})
    , m_sun(Planets())
    , m_earth(Planets(), PlanetKind::Earth, kEarthRadius)
    , m_fx(Assets().SoftDot(), 5000)
    , m_boosterFlames{{{}, 280.0f}, {{}, 280.0f}}
    , m_boosterSmoke{{{}, 45.0f}, {{}, 45.0f}}
    , m_steam({0.0f, 0.5f, 0.0f}, 90.0f)
{
    auto tank = std::make_unique<ExternalTank>(Assets().GetModel("assets/models/tank.glb"));
    m_tank = tank.get();
    m_parts.push_back(std::move(tank));
    for (int i = 0; i < 2; ++i)
    {
        auto booster = std::make_unique<Booster>(Assets().GetModel("assets/models/booster.glb"),
                                                 i == 0 ? -1.0f : 1.0f);
        m_boosters[i] = booster.get();
        m_parts.push_back(std::move(booster));
    }

    m_shuttle.SetScripted(true);
    m_shuttle.SetEnginesOn(false);
    m_earth.SetShowHalo(false);    // we start inside the atmosphere
    m_earth.SetShowClouds(false);  // seen edge-on from low orbit they form a dark band

    UpdateStack(0.0f);
    m_camera.Cut({0.0f, 0.0f, 0.0f}, {24.0f, 7.0f, 18.0f}, {0.0f, 9.0f, 0.0f});
}

void LaunchState::GoToFlight()
{
    if (m_leaving) return;
    m_leaving = true;
    Manager().ChangeState(std::make_unique<FlightState>(Context(), true));
}

void LaunchState::Update(float deltaSeconds)
{
    if (!Manager().IsTransitioning() && (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)))
    {
        GoToFlight();
    }

    // Holding SHIFT fast-forwards: the same story, told four times faster. We
    // run four normal-sized steps (not one big one) so nothing jumps or skips.
    m_fastForward = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
    const int steps = m_fastForward ? 4 : 1;
    for (int i = 0; i < steps && !m_leaving; ++i) Step(deltaSeconds);
}

void LaunchState::Step(float deltaSeconds)
{
    const int countdownBefore = m_sequence.Countdown();
    m_sequence.Update(deltaSeconds);
    PlaySounds(countdownBefore);
    UpdateStack(deltaSeconds);
    HandleSeparations();
    for (auto& part : m_parts) part->Update(deltaSeconds);  // polymorphic calls
    UpdateEffects(deltaSeconds);
    UpdateCamera();
    m_camera.Update(deltaSeconds);

    // Things that need the camera's new position.
    const Camera3D& view = m_camera.View();
    m_sun.SetCamera(view);
    m_earth.SetViewPosition(view.position);
    const Vector3 stack = m_sequence.Position();
    m_earth.SetPosition({stack.x, -kEarthRadius - 2.0f, stack.z});

    m_flash = std::max(0.0f, m_flash - deltaSeconds * 2.0f);
    if (m_sequence.IsFinished()) GoToFlight();
}

void LaunchState::PlaySounds(int countdownBefore)
{
    const float t = m_sequence.Time();

    // A beep for each new countdown number; a higher one at zero.
    if (t < LaunchSequence::kLiftoff && m_sequence.Countdown() != countdownBefore)
    {
        Audio().Play(AudioManager::Effect::Beep, 0.6f, 1.0f);
    }
    if (m_sequence.Crossed(LaunchSequence::kLiftoff)) Audio().Play(AudioManager::Effect::Beep, 0.7f, 1.5f);

    if (m_sequence.Crossed(LaunchSequence::kBoosterSeparation) || m_sequence.Crossed(LaunchSequence::kTankSeparation))
    {
        Audio().Play(AudioManager::Effect::Separation, 0.9f);
    }

    // The roar: grows at ignition, loudest at liftoff, thins out as the air does.
    float roar = 0.0f;
    if (t >= LaunchSequence::kIgnition) roar = 0.5f;
    if (t >= LaunchSequence::kLiftoff) roar = 1.0f - 0.7f * Clamp(m_sequence.Altitude() / 700.0f, 0.0f, 1.0f);
    if (t >= LaunchSequence::kBoosterSeparation) roar = 0.25f;
    if (t >= LaunchSequence::kTankSeparation) roar = 0.0f;
    if (roar > 0.0f) Audio().KeepLoop(AudioManager::Loop::Rumble, roar);
}

void LaunchState::UpdateStack(float deltaSeconds)
{
    // Nose up on the pad (90 degrees), then leaning over during the climb.
    m_shuttle.SetPosition(m_sequence.Position());
    m_shuttle.SetOrientation(MatrixRotateX(m_sequence.PitchDegrees() * DEG2RAD));

    const float t = m_sequence.Time();
    m_shuttle.SetEnginesOn(t >= LaunchSequence::kIgnition && t < LaunchSequence::kTankSeparation);
    m_shuttle.Update(deltaSeconds);

    const Matrix stack = m_shuttle.WorldTransform();
    for (auto& part : m_parts)
    {
        if (part->IsAttached()) part->Follow(stack);
    }
}

void LaunchState::HandleSeparations()
{
    const Vector3 velocity = m_sequence.Velocity();

    if (m_sequence.Crossed(LaunchSequence::kBoosterSeparation))
    {
        for (int i = 0; i < 2; ++i)
        {
            // Push each booster outwards, sideways from the stack, and tumble it.
            const float side = i == 0 ? -1.0f : 1.0f;
            const Vector3 push = {side * 7.0f, 0.0f, 0.0f};
            m_boosters[i]->Detach(Vector3Add(Vector3Scale(velocity, 0.82f), push), {0.3f, 0.0f, side}, 35.0f);
            for (int k = 0; k < 25; ++k) m_fx.Emit(m_boosters[i]->Position(), velocity, kFlash);
        }
        m_flash = 0.6f;
        m_camera.AddShake(0.4f);
    }

    if (m_sequence.Crossed(LaunchSequence::kTankSeparation))
    {
        // The tank drops away from the belly, turning slowly end over end.
        const Vector3 belly = Vector3Subtract(m_tank->Position(), m_shuttle.Position());
        const Vector3 drift = Vector3Scale(Vector3Normalize(belly), 2.5f);
        m_tank->Detach(Vector3Add(Vector3Scale(velocity, 0.96f), drift), {1.0f, 0.0f, 0.2f}, 8.0f);
    }
}

void LaunchState::UpdateEffects(float deltaSeconds)
{
    const float t = m_sequence.Time();
    m_fx.Update(deltaSeconds, {1.5f, 0.0f, 0.0f});  // a light wind blows the smoke

    // Steam billowing sideways out of the flame trench at ignition and liftoff.
    if (t >= LaunchSequence::kIgnition && t < LaunchSequence::kLiftoff + 4.0f)
    {
        m_steam.Update(deltaSeconds, m_fx, {0.0f, 1.0f, 0.0f}, kSteam);
    }

    // Booster fire and smoke from liftoff until separation.
    if (t >= LaunchSequence::kLiftoff && t < LaunchSequence::kBoosterSeparation)
    {
        const Vector3 exhaust = Vector3Scale(m_sequence.Direction(), -1.0f);
        const Vector3 fireVelocity = Vector3Add(m_sequence.Velocity(), Vector3Scale(exhaust, 45.0f));
        for (int i = 0; i < 2; ++i)
        {
            m_boosterFlames[i].SetPosition(m_boosters[i]->Nozzle());
            m_boosterFlames[i].Update(deltaSeconds, m_fx, fireVelocity, kBoosterFire);
            if (m_sequence.Altitude() < 600.0f)  // no smoke trail once out of the air
            {
                m_boosterSmoke[i].SetPosition(m_boosters[i]->Nozzle());
                m_boosterSmoke[i].Update(deltaSeconds, m_fx, Vector3Scale(exhaust, 6.0f), kBoosterSmoke);
            }
        }
    }

    // Rumble: builds at ignition, strongest at liftoff, fades as it climbs.
    float rumble = 0.0f;
    if (t >= LaunchSequence::kIgnition) rumble = 0.12f * SmoothStep(LaunchSequence::kIgnition, LaunchSequence::kLiftoff, t);
    if (t >= LaunchSequence::kLiftoff) rumble = 0.25f * (1.0f - SmoothStep(LaunchSequence::kLiftoff, 20.0f, t)) + 0.03f;
    if (t >= LaunchSequence::kTankSeparation) rumble = 0.0f;
    m_camera.SetRumble(rumble);
}

void LaunchState::UpdateCamera()
{
    const float t = m_sequence.Time();
    const Vector3 stack = m_sequence.Position();
    const Vector3 nose = m_sequence.Direction();
    const Vector3 origin = {0.0f, 0.0f, 0.0f};
    const Vector3 groundCamera = {16.0f, 2.0f, 18.0f};

    switch (m_sequence.CurrentPhase())
    {
    case Phase::Pad:
    {
        // A slow circle around the stack on the pad.
        const float angle = 0.9f + t * 0.22f;
        m_camera.SetShot(origin, {std::sin(angle) * 30.0f, 7.0f + t, std::cos(angle) * 30.0f}, {0.0f, 9.0f, 0.0f}, 8.0f);
        break;
    }
    case Phase::Ignition:
        m_camera.SetShot(origin, groundCamera, {0.0f, 7.0f, 0.0f}, 2.0f);
        break;
    case Phase::Liftoff:
        // A camera standing on the ground watches it rise, then we pull back
        // and follow it up.
        if (t < 13.0f)
            m_camera.SetShot(stack, Vector3Subtract(groundCamera, stack), origin, 12.0f);
        else
            m_camera.SetShot(stack, {34.0f, -14.0f, 40.0f}, origin, 0.8f);
        break;
    case Phase::Ascent:
        m_camera.SetShot(stack, {30.0f, -5.0f, 24.0f}, Vector3Scale(nose, 4.0f), 0.8f);
        break;
    case Phase::BoosterSeparation:
        m_camera.SetShot(stack, {18.0f, 6.0f, 20.0f}, Vector3Scale(nose, 3.0f), 1.0f);
        break;
    case Phase::TankSeparation:
        m_camera.SetShot(stack, {14.0f, 9.0f, 10.0f}, origin, 1.2f);
        break;
    case Phase::Orbit:
        // Swing round behind the shuttle: nearly the view the game starts with.
        m_camera.SetShot(stack, {0.0f, 3.2f, 13.0f}, {0.0f, 0.0f, -12.0f}, 1.0f);
        break;
    }
}

void LaunchState::Draw() const
{
    // The sky darkens from dawn blue to black as the shuttle climbs.
    const float space = SmoothStep(80.0f, 700.0f, m_sequence.Altitude());
    ClearBackground(ColorLerp(kDawnSky, BLACK, space));

    const Camera3D& view = m_camera.View();
    BeginMode3D(view);
    m_stars.Draw(view, SmoothStep(300.0f, 800.0f, m_sequence.Altitude()));
    m_sun.Draw();
    m_earth.Draw();
    if (m_sequence.Altitude() < 1500.0f) DrawGround();
    m_tower.Draw();
    for (const auto& part : m_parts) part->Draw();  // polymorphic calls
    m_shuttle.Draw();
    m_fx.Draw();
    if (m_sequence.Altitude() < 1500.0f) m_scenery.DrawClouds(view, Assets().SoftDot());
    EndMode3D();

    DrawOverlay();
}

void LaunchState::DrawGround() const
{
    DrawCylinder({0.0f, -0.06f, 0.0f}, 600.0f, 600.0f, 0.05f, 64, Color{86, 104, 70, 255});  // land
    DrawCube({0.0f, -0.5f, 0.0f}, 26.0f, 1.0f, 26.0f, Color{150, 148, 142, 255});           // concrete pad
    DrawCube({0.0f, -0.48f, 0.0f}, 5.0f, 1.02f, 26.2f, Color{60, 58, 56, 255});               // flame trench
    m_scenery.DrawGround();
}

void LaunchState::DrawOverlay() const
{
    const int width = GetScreenWidth();
    const int height = GetScreenHeight();
    const int text = height / 36;
    const float t = m_sequence.Time();

    if (m_flash > 0.0f) DrawRectangle(0, 0, width, height, Fade(WHITE, m_flash * 0.5f));

    if (t < LaunchSequence::kLiftoff + 1.5f)
    {
        DrawCentred(TextFormat("T-%02i", m_sequence.Countdown()), height / 6, height / 8, kWhite);
    }
    if (m_sequence.CurrentPhase() == Phase::Orbit)
    {
        DrawCentred("ORBIT ACHIEVED", height / 5, height / 12, kWhite);
    }

    // Lower left: phase name, and altitude/speed once flying.
    const int left = text * 2;
    const int top = height - text * 6;
    DrawText(m_sequence.PhaseName(), left, top, text * 3 / 2, kWhite);
    if (t >= LaunchSequence::kLiftoff)
    {
        DrawText(TextFormat("ALTITUDE  %.1f km", m_sequence.Altitude() * 0.13f), left, top + text * 2, text, kBlue);
        DrawText(TextFormat("SPEED     %i km/h", static_cast<int>(m_sequence.Speed() * 130.0f)), left,
                 top + text * 3 + 4, text, kBlue);
    }

    const char* skip = "ENTER to skip";
    DrawText(skip, width - MeasureText(skip, text) - left, height - text * 2, text, Fade(kBlue, 0.8f));
    const char* fast = m_fastForward ? ">> FAST FORWARD x4" : "Hold SHIFT to fast-forward";
    DrawText(fast, width - MeasureText(fast, text) - left, height - text * 7 / 2, text,
             m_fastForward ? kWhite : Fade(kBlue, 0.8f));
}

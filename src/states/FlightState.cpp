#include "states/FlightState.h"

#include <memory>  // std::make_unique

#include "core/AssetManager.h"
#include "core/GameStateManager.h"
#include "fx/Effects.h"
#include "objects/ProtectedObject.h"
#include "raylib.h"
#include "raymath.h"
#include "states/GameOverState.h"
#include "states/TitleState.h"
#include "systems/AudioManager.h"

namespace
{
constexpr float kUnitsPerKm = 10.0f;  // how world units convert to the "km" shown
const Color kWhite = {235, 240, 245, 255};
const Color kAmber = {255, 190, 90, 255};

bool AnyKeyDown(int keyA, int keyB)
{
    return IsKeyDown(keyA) || IsKeyDown(keyB);
}

// Shortest distance from point p to the line segment a-b. Fast things can jump
// past each other in one frame, so we test the whole path, not just the end.
float DistanceToSegment(Vector3 p, Vector3 a, Vector3 b)
{
    const Vector3 ab = Vector3Subtract(b, a);
    const float lengthSquared = Vector3LengthSqr(ab);
    const float t = lengthSquared > 0.0f
                        ? Clamp(Vector3DotProduct(Vector3Subtract(p, a), ab) / lengthSquared, 0.0f, 1.0f)
                        : 0.0f;
    return Vector3Distance(p, Vector3Add(a, Vector3Scale(ab, t)));
}
}  // namespace

FlightState::FlightState(GameContext& context)
    : GameState(context)
    , m_shuttle(Assets().GetModel("assets/models/shuttle.glb"), Assets().SoftDot())  // nullptr -> fallback
    , m_camera(m_shuttle)
    , m_planetField(Planets())
    , m_skySun(Planets())
    , m_field(Assets())
    , m_particles(Assets().SoftDot(), 1500)
    , m_damageSmoke({0.0f, 0.0f, 0.0f}, 30.0f)
{
}

ShuttleControls FlightState::ReadControls() const
{
    ShuttleControls controls;
    if (m_over) return controls;  // no steering after the run has ended

    if (AnyKeyDown(KEY_A, KEY_LEFT))  controls.horizontal -= 1.0f;
    if (AnyKeyDown(KEY_D, KEY_RIGHT)) controls.horizontal += 1.0f;
    if (AnyKeyDown(KEY_W, KEY_UP))    controls.vertical += 1.0f;
    if (AnyKeyDown(KEY_S, KEY_DOWN))  controls.vertical -= 1.0f;

    controls.boost = AnyKeyDown(KEY_LEFT_SHIFT, KEY_RIGHT_SHIFT);
    controls.fire = IsKeyDown(KEY_SPACE);
    return controls;
}

void FlightState::Update(float deltaSeconds)
{
    if (Manager().IsTransitioning() && m_paused) return;
    if (!Manager().IsTransitioning() && !m_over && (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)))
    {
        m_paused = !m_paused;
        m_menuChoice = 0;
        return;
    }
    if (m_paused)
    {
        UpdatePauseMenu();
        return;
    }

    m_shuttle.SetControls(ReadControls());
    m_shuttle.Update(deltaSeconds);
    if (m_shuttle.Cannon().FiredThisFrame())
    {
        Audio().Play(AudioManager::Effect::Laser, 0.35f, m_random.Range(0.92f, 1.08f));
    }
    if (!m_shuttle.IsDestroyed())
    {
        Audio().KeepLoop(AudioManager::Loop::Engine, m_shuttle.IsBoosting() ? 0.55f : 0.3f);
    }
    m_camera.Update(deltaSeconds);
    m_dust.Update(deltaSeconds, m_shuttle.ForwardSpeed());
    m_field.Update(deltaSeconds, m_shuttle.ForwardSpeed(), m_shuttle.Position());
    m_particles.Update(deltaSeconds, {0.0f, 0.0f, m_shuttle.ForwardSpeed() * 0.25f});
    if (!m_shuttle.IsDestroyed() && m_shuttle.Health() < 35.0f)
    {
        const ParticleStyle smoke = {{120, 115, 110, 120}, {60, 60, 60, 0}, 0.4f, 1.3f, 0.25f, 0.5f, 1.0f, false};
        const Vector3 ship = m_shuttle.Position();
        m_damageSmoke.SetPosition({ship.x, ship.y + 0.3f, ship.z + 2.5f});
        m_damageSmoke.Update(deltaSeconds, m_particles, {0.0f, 1.5f, -8.0f}, smoke);
    }
    m_hud.Update(deltaSeconds);
    m_planetField.Update(deltaSeconds, m_shuttle.ForwardSpeed());
    m_skySun.Update(deltaSeconds);

    if (!m_over)
    {
        m_distance += m_shuttle.ForwardSpeed() * deltaSeconds;

        // One point for every km flown.
        m_scoreCarry += m_shuttle.ForwardSpeed() * deltaSeconds / kUnitsPerKm;
        const int whole = static_cast<int>(m_scoreCarry);
        m_scoreCarry -= static_cast<float>(whole);
        m_score.Add(whole);

        CheckLaserHits();
        CheckShuttleHits();
    }

    CheckGameOver(deltaSeconds);
}

void FlightState::CheckLaserHits()
{
    m_shuttle.Cannon().Bolts().ForEachActive([&](LaserBolt& bolt) {
        m_field.Obstacles().ForEachActive([&](Obstacle& obstacle) {
            if (!bolt.IsActive()) return;  // already used up on another target

            // Stretch the bolt's path by the obstacle's own movement.
            const float moved = obstacle.Position().z - obstacle.PreviousPosition().z;
            Vector3 end = bolt.Position();
            end.z -= moved;
            const float reach = obstacle.Radius() + bolt.Radius() + 0.3f;
            if (DistanceToSegment(obstacle.Position(), bolt.PreviousPosition(), end) > reach) return;

            bolt.SetActive(false);
            const HitResult result = obstacle.OnShot();
            const bool destroyed = !obstacle.IsActive();
            if (destroyed) Audio().Play(AudioManager::Effect::Hit, 0.5f, m_random.Range(0.7f, 1.0f));
            if (destroyed) Effects::Break(m_particles, obstacle.Position(), obstacle.DebrisColor(), obstacle.Radius());
            else Effects::Sparks(m_particles, bolt.Position());
            Apply(result, obstacle);
        });
    });
}

void FlightState::CheckShuttleHits()
{
    const Vector3 ship = m_shuttle.Position();

    m_field.Obstacles().ForEachActive([&](Obstacle& obstacle) {
        const float reach = m_shuttle.Radius() + obstacle.Radius() * 0.85f;

        if (DistanceToSegment(ship, obstacle.PreviousPosition(), obstacle.Position()) < reach)
        {
            if (m_shuttle.IsInvulnerable()) return;
            const HitResult result = obstacle.OnCollision();
            Effects::Break(m_particles, obstacle.Position(), obstacle.DebrisColor(), obstacle.Radius());
            Apply(result, obstacle);
        }
        else if (obstacle.ConsumePassed(ship.z) && !obstacle.IsProtected())
        {
            // Near miss: a rock slipped past very close.
            const float side = Vector2Distance({ship.x, ship.y},
                                               {obstacle.Position().x, obstacle.Position().y});
            if (side < reach + 2.5f)
            {
                m_score.Add(25);
                m_hud.ShowMessage("NEAR MISS  +25", kWhite);
            }
        }
    });
}

void FlightState::Apply(const HitResult& result, const Obstacle& obstacle)
{
    m_score.Add(result.score);

    if (result.damage > 0.0f)
    {
        m_shuttle.TakeDamage(result.damage);
        m_camera.AddShake(0.2f + result.damage * 0.02f);
        m_hud.Flash();
        Audio().Play(AudioManager::Effect::Hit, 0.9f, 0.7f);
    }

    if (result.warnings > 0)
    {
        m_warnings += result.warnings;
        const auto* protectedObject = dynamic_cast<const ProtectedObject*>(&obstacle);
        const char* what = protectedObject != nullptr ? protectedObject->Label() : "OBJECT";
        m_hud.ShowMessage(TextFormat("MISSION WARNING: %s LOST", what), kAmber);
        Audio().Play(AudioManager::Effect::Warning, 0.6f);
    }
}

void FlightState::CheckGameOver(float deltaSeconds)
{
    if (!m_over && (m_shuttle.IsDestroyed() || m_warnings >= kMaxWarnings))
    {
        m_over = true;
        m_endTimer = 1.8f;  // let the player see what happened
        if (m_shuttle.IsDestroyed())
        {
            Effects::Explosion(m_particles, m_shuttle.Position());
            Audio().Play(AudioManager::Effect::Explosion, 1.0f);
            m_camera.AddShake(1.5f);
        }
        return;
    }

    if (!m_over) return;

    m_endTimer -= deltaSeconds;
    if (m_endTimer <= 0.0f && !Manager().IsTransitioning())
    {
        RunResult result;
        result.newBest = m_score.SaveIfBest();
        result.score = m_score.Score();
        result.best = m_score.Best();
        result.distanceKm = m_distance / kUnitsPerKm;
        result.shuttleLost = m_shuttle.IsDestroyed();
        Manager().ChangeState(std::make_unique<GameOverState>(Context(), result));
    }
}

void FlightState::Draw() const
{
    ClearBackground(BLACK);

    BeginMode3D(m_camera.View());
    m_stars.Draw(m_camera.View());  // background first
    m_skySun.SetCamera(m_camera.View());
    m_skySun.Draw();
    m_planetField.Draw(m_camera.View());
    m_dust.Draw();
    m_field.Draw();
    m_shuttle.Draw();
    m_particles.Draw();
    EndMode3D();

    m_hud.Draw(m_shuttle, m_field, m_camera.View(), m_score.Score(), m_distance / kUnitsPerKm,
               m_warnings, kMaxWarnings);

    if (m_paused) DrawPauseMenu();
}

namespace
{
const char* const kMenuItems[] = {"RESUME", "RESTART", "QUIT TO TITLE"};
constexpr int kMenuCount = 3;
}

void FlightState::UpdatePauseMenu()
{
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) m_menuChoice = (m_menuChoice + kMenuCount - 1) % kMenuCount;
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) m_menuChoice = (m_menuChoice + 1) % kMenuCount;
    if (!IsKeyPressed(KEY_ENTER) && !IsKeyPressed(KEY_KP_ENTER)) return;

    switch (m_menuChoice)
    {
    case 0: m_paused = false; break;
    case 1: Manager().ChangeState(std::make_unique<FlightState>(Context())); break;
    default: Manager().ChangeState(std::make_unique<TitleState>(Context())); break;
    }
}

void FlightState::DrawPauseMenu() const
{
    const int width = GetScreenWidth();
    const int height = GetScreenHeight();
    const int size = height / 22;
    const Color blue = {150, 190, 225, 255};

    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.55f));
    const int boxWidth = size * 12;
    const int boxHeight = size * 9;
    const int x = (width - boxWidth) / 2;
    const int y = (height - boxHeight) / 2;
    DrawRectangleLines(x, y, boxWidth, boxHeight, blue);

    DrawText("PAUSED", x + size, y + size, size * 3 / 2, kWhite);
    for (int i = 0; i < kMenuCount; ++i)
    {
        const int itemY = y + size * 4 + i * size * 3 / 2;
        const bool chosen = i == m_menuChoice;
        if (chosen) DrawText(">", x + size, itemY, size, kWhite);
        DrawText(kMenuItems[i], x + size * 2, itemY, size, chosen ? kWhite : blue);
    }
    DrawText("UP / DOWN to choose, ENTER to select, P to resume", x, y + boxHeight + size / 2, size / 2, blue);
}

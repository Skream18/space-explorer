#include "states/FlightState.h"

#include <memory>  // std::make_unique
#include <string>

#include "core/AssetManager.h"
#include "core/GameStateManager.h"
#include "raylib.h"
#include "states/TitleState.h"

namespace
{
const char* const kShuttleModelPath = "assets/models/shuttle.glb";

const Color kHudWhite = {235, 240, 245, 255};
const Color kHudBlue  = {150, 190, 225, 255};

constexpr float kUnitsPerKm = 10.0f;  // how world units convert to the "km" shown

// True if any of the given keys is held down.
bool AnyKeyDown(int keyA, int keyB)
{
    return IsKeyDown(keyA) || IsKeyDown(keyB);
}

// A thin outlined bar: label, frame, and a fill for 'fraction' (0..1).
void DrawMeter(const char* label, int x, int y, int width, int textSize, float fraction)
{
    const int height = textSize / 2;
    DrawText(label, x, y, textSize, kHudBlue);
    const int barY = y + textSize + 4;
    DrawRectangleLines(x, barY, width, height, kHudBlue);
    DrawRectangle(x + 2, barY + 2, static_cast<int>(static_cast<float>(width - 4) * fraction),
                  height - 4, kHudWhite);
}
}  // namespace

FlightState::FlightState(GameContext& context)
    : GameState(context)
    , m_shuttle(Assets().GetModel(kShuttleModelPath))  // nullptr -> fallback shuttle
    , m_camera(m_shuttle)
{
}

ShuttleControls FlightState::ReadControls() const
{
    ShuttleControls controls;

    // Each pair of keys gives -1, 0 or +1 on its axis.
    if (AnyKeyDown(KEY_A, KEY_LEFT))  controls.horizontal -= 1.0f;
    if (AnyKeyDown(KEY_D, KEY_RIGHT)) controls.horizontal += 1.0f;
    if (AnyKeyDown(KEY_W, KEY_UP))    controls.vertical += 1.0f;
    if (AnyKeyDown(KEY_S, KEY_DOWN))  controls.vertical -= 1.0f;

    controls.boost = AnyKeyDown(KEY_LEFT_SHIFT, KEY_RIGHT_SHIFT);
    return controls;
}

void FlightState::Update(float deltaSeconds)
{
    if (!Manager().IsTransitioning() && IsKeyPressed(KEY_ESCAPE))
    {
        Manager().ChangeState(std::make_unique<TitleState>(Context()));
        return;
    }

    m_shuttle.SetControls(ReadControls());
    m_shuttle.Update(deltaSeconds);
    m_camera.Update(deltaSeconds);
    m_dust.Update(deltaSeconds, m_shuttle.ForwardSpeed());

    m_distance += m_shuttle.ForwardSpeed() * deltaSeconds;
}

void FlightState::Draw() const
{
    ClearBackground(BLACK);

    BeginMode3D(m_camera.View());
    m_stars.Draw(m_camera.View());  // background first
    m_dust.Draw();
    m_shuttle.Draw();
    EndMode3D();

    DrawReadouts();
}

void FlightState::DrawReadouts() const
{
    // A simple placeholder readout; milestone 3 replaces it with the HUD class.
    const int height = GetScreenHeight();
    const int size   = height / 40;
    const int left   = size * 2;
    const int top    = height - size * 9;

    const std::string speed = "SPEED     " + std::to_string(static_cast<int>(m_shuttle.ForwardSpeed() * 36.0f)) + " km/h";
    const std::string distance = "DISTANCE  " + std::to_string(static_cast<int>(m_distance / kUnitsPerKm)) + " km";
    DrawText(speed.c_str(), left, top, size, kHudWhite);
    DrawText(distance.c_str(), left, top + size + 6, size, kHudWhite);

    const int meterWidth = size * 10;
    DrawMeter("HULL", left, top + size * 3, meterWidth, size, m_shuttle.Health() / Shuttle::kMaxHealth);
    DrawMeter("BOOST", left + meterWidth + size * 2, top + size * 3, meterWidth, size, m_shuttle.BoostFraction());

    const char* help = "WASD / arrows: steer    SHIFT: boost    ESC: title";
    DrawText(help, GetScreenWidth() - MeasureText(help, size) - left, height - size * 2, size,
             Fade(kHudBlue, 0.7f));
}

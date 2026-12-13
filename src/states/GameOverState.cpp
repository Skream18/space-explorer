#include "states/GameOverState.h"

#include <memory>

#include "core/GameStateManager.h"
#include "raylib.h"
#include "states/FlightState.h"

namespace
{
void DrawCentred(const char* text, int y, int size, Color color)
{
    DrawText(text, (GetScreenWidth() - MeasureText(text, size)) / 2, y, size, color);
}
}

void GameOverState::Update(float /*deltaSeconds*/)
{
    if (Manager().IsTransitioning()) return;

    if (IsKeyPressed(KEY_R))
    {
        Manager().ChangeState(std::make_unique<FlightState>(Context()));
    }
    else if (IsKeyPressed(KEY_ESCAPE))
    {
        Manager().RequestQuit();
    }
}

void GameOverState::Draw() const
{
    const Color white = {235, 240, 245, 255};
    const Color blue = {150, 190, 225, 255};

    ClearBackground(BLACK);
    Camera3D camera{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}, 60.0f, CAMERA_PERSPECTIVE};
    BeginMode3D(camera);
    m_stars.Draw(camera);
    EndMode3D();

    const int h = GetScreenHeight();
    const int small = h / 30;

    DrawCentred(m_result.shuttleLost ? "SHUTTLE LOST" : "MISSION FAILED", h / 5, h / 10, white);
    DrawCentred(m_result.shuttleLost ? "The hull could not take any more." : "All three lives were lost to satellite hits.",
                h / 5 + h / 8, small, blue);
    DrawCentred(TextFormat("SCORE  %i", m_result.score), h / 2, small * 2, white);
    DrawCentred(TextFormat("DISTANCE  %i km", static_cast<int>(m_result.distanceKm)), h / 2 + small * 3, small, blue);
    DrawCentred(TextFormat(m_result.newBest ? "NEW BEST  %i" : "BEST  %i", m_result.best), h / 2 + small * 9 / 2, small, blue);
    DrawCentred("Press R to restart, ESC to quit", h * 5 / 6, small, white);
}

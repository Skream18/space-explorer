#include "core/Game.h"

#include <algorithm>  // std::min
#include <memory>     // std::make_unique

#include "raylib.h"
#include "rlgl.h"
#include "states/TitleState.h"

namespace
{
constexpr int kStartWidth  = 1280;
constexpr int kStartHeight = 720;
}  // namespace

// The member initialiser list (after the ':') builds the window first.
Game::Game()
    : m_window(kStartWidth, kStartHeight, "SPACE EXPLORE")
    , m_context{m_states, m_assets, m_planets, m_audio}
{
    // The camera only draws things between these two distances. raylib's
    // default far limit (1000) would cut off the stars and distant planets.
    rlSetClipPlanes(0.5, 6000.0);

    m_states.ChangeState(std::make_unique<TitleState>(m_context));
}

void Game::Run()
{
    while (!m_window.ShouldClose() && !m_states.QuitRequested())
    {
        // Time since the last frame, in seconds (about 0.0167 at 60 FPS).
        const float deltaSeconds = std::min(GetFrameTime(), kMaxDeltaSeconds);

        // F3 works on every screen, so Game handles it rather than a state.
        if (IsKeyPressed(KEY_F3))
        {
            m_showFps = !m_showFps;
        }
        if (IsKeyPressed(KEY_M))  // mute, on every screen
        {
            m_audio.ToggleMute();
        }

        m_states.Update(deltaSeconds);
        m_audio.Update(deltaSeconds);

        BeginDrawing();
        m_states.Draw();
        if (m_showFps)
        {
            DrawFPS(10, 10);
        }
        if (m_audio.IsMuted())
        {
            DrawText("MUTED", GetScreenWidth() - 90, 10, 20, Color{150, 190, 225, 255});
        }
        EndDrawing();
    }
}

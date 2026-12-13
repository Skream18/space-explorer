#pragma once
// =============================================================================
//  Game - the top-level object. It owns the window and the screens, and runs
//  the main loop: read input -> update -> draw, about 60 times per second.
//
//  OOP idea: composition. Game is built from smaller objects (a Window and a
//  GameStateManager) instead of doing everything itself.
// =============================================================================

#include "core/AssetManager.h"
#include "core/GameContext.h"
#include "core/GameStateManager.h"
#include "core/Window.h"
#include "systems/AudioManager.h"
#include "world/PlanetLibrary.h"

class Game
{
public:
    Game();

    // Runs until the window is closed or a screen asks to quit.
    void Run();

private:
    // ORDER MATTERS. C++ builds members top to bottom and destroys them bottom
    // to top. The window must exist before any screen loads graphics, and must
    // still exist while screens free their graphics. So the window comes first,
    // then the assets, then the screens that use them.
    Window           m_window;
    AssetManager     m_assets;   // destroyed after the screens that use its models
    PlanetLibrary    m_planets;
    AudioManager     m_audio;
    GameStateManager m_states;
    GameContext      m_context;  // references to m_states and m_assets

    bool m_showFps = false;  // toggled with F3

    // If the game freezes for a moment (dragging the window, loading), the next
    // frame's time step could be huge and objects would jump. We cap it.
    static constexpr float kMaxDeltaSeconds = 1.0f / 20.0f;
};

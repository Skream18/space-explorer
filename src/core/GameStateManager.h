#pragma once
// =============================================================================
//  GameStateManager - keeps track of which screen is active and switches
//  between screens with a smooth fade to black.
//
//  OOP ideas:
//   * Composition  : the manager HAS a current screen (it owns it).
//   * Polymorphism : it stores a pointer to the base class GameState, so it
//                    works with any screen, including ones written later.
//   * Ownership    : std::unique_ptr means "I own this object and will delete
//                    it automatically". No manual 'delete' anywhere.
// =============================================================================

#include <memory>

#include "core/GameState.h"

class GameStateManager
{
public:
    GameStateManager() = default;

    // Asks for a new screen. The current screen fades out, the new one
    // replaces it, then fades in. If no screen is active yet, the new one
    // starts immediately (fading in from black).
    void ChangeState(std::unique_ptr<GameState> next);

    // Called once per frame by Game.
    void Update(float deltaSeconds);
    void Draw() const;

    // Any screen can ask the whole game to close.
    void RequestQuit() { m_quitRequested = true; }
    bool QuitRequested() const { return m_quitRequested; }

    // True while a fade is running. Screens can use it to ignore input.
    bool IsTransitioning() const { return m_fade != FadeStage::None; }

private:
    // The three stages of a screen change.
    enum class FadeStage
    {
        None,  // nothing happening
        Out,   // current screen darkening to black
        In     // new screen appearing from black
    };

    void SwapToPendingState();

    std::unique_ptr<GameState> m_current;  // the screen being shown
    std::unique_ptr<GameState> m_pending;  // the screen waiting to replace it

    FadeStage m_fade = FadeStage::None;
    float m_fadeAlpha = 0.0f;  // 0 = fully visible, 1 = fully black
    bool  m_quitRequested = false;

    // 'static constexpr' = one fixed value shared by the whole class.
    static constexpr float kFadeSeconds = 0.5f;
};

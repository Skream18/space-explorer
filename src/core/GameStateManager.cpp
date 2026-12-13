#include "core/GameStateManager.h"

#include <algorithm>  // std::min, std::max
#include <utility>    // std::move

#include "raylib.h"

void GameStateManager::ChangeState(std::unique_ptr<GameState> next)
{
    if (!next)
    {
        return;  // nothing to switch to
    }

    // First screen of the game: show it right away, fading in from black.
    if (!m_current)
    {
        m_pending = std::move(next);
        SwapToPendingState();
        return;
    }

    // Already fading out towards another screen? Ignore extra requests
    // (for example the player pressing ENTER twice quickly).
    if (m_fade == FadeStage::Out)
    {
        return;
    }

    // Important: we do NOT replace the current screen here. This function is
    // usually called from inside the current screen's own Update(). Deleting
    // that screen while its code is still running would crash. Instead we park
    // the new screen in m_pending and swap later, in our own Update().
    m_pending = std::move(next);
    m_fade = FadeStage::Out;
}

void GameStateManager::Update(float deltaSeconds)
{
    const float fadeStep = deltaSeconds / kFadeSeconds;

    switch (m_fade)
    {
    case FadeStage::Out:
        // Darken. The old screen is frozen while it fades out.
        m_fadeAlpha = std::min(1.0f, m_fadeAlpha + fadeStep);
        if (m_fadeAlpha >= 1.0f)
        {
            SwapToPendingState();  // fully black: safe moment to swap
        }
        return;

    case FadeStage::In:
        // Brighten while the new screen is already running.
        m_fadeAlpha = std::max(0.0f, m_fadeAlpha - fadeStep);
        if (m_fadeAlpha <= 0.0f)
        {
            m_fade = FadeStage::None;
        }
        break;

    case FadeStage::None:
        break;
    }

    if (m_current)
    {
        m_current->Update(deltaSeconds);  // polymorphic call
    }
}

void GameStateManager::Draw() const
{
    if (m_current)
    {
        m_current->Draw();  // polymorphic call
    }

    // Draw a black rectangle over the whole window. Its transparency is the
    // fade amount, which is what produces the fade-to-black effect.
    if (m_fadeAlpha > 0.0f)
    {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, m_fadeAlpha));
    }
}

void GameStateManager::SwapToPendingState()
{
    if (m_current)
    {
        m_current->Exit();
    }

    // Moving one unique_ptr into another deletes the old screen automatically.
    m_current = std::move(m_pending);

    TraceLog(LOG_INFO, "STATE: entering %s", m_current->Name());
    m_current->Enter();

    m_fade = FadeStage::In;
    m_fadeAlpha = 1.0f;
}

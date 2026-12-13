#pragma once
// GameOverState - shows how the run went. R restarts, ESC quits.

#include "core/GameState.h"
#include "world/StarField.h"

// The facts about a finished run, handed from FlightState to this screen.
struct RunResult
{
    int   score = 0;
    int   best = 0;
    float distanceKm = 0.0f;
    bool  newBest = false;
    bool  shuttleLost = true;  // false = too many mission warnings
};

class GameOverState : public GameState
{
public:
    GameOverState(GameContext& context, const RunResult& result)
        : GameState(context), m_result(result) {}

    void Update(float deltaSeconds) override;
    void Draw() const override;
    const char* Name() const override { return "GameOverState"; }

private:
    RunResult m_result;
    StarField m_stars{1500};
};

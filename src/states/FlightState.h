#pragma once
// =============================================================================
//  FlightState - the main gameplay screen.
//
//  Milestone 1: a placeholder, so we can test switching screens and the fade.
//  Milestone 2 adds the shuttle, camera and stars; milestone 3 the obstacles.
// =============================================================================

#include "core/GameState.h"

class FlightState : public GameState
{
public:
    explicit FlightState(GameStateManager& manager) : GameState(manager) {}

    void Update(float deltaSeconds) override;
    void Draw() const override;
    const char* Name() const override { return "FlightState"; }
};

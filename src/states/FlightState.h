#pragma once
// =============================================================================
//  FlightState - the main gameplay screen.
//
//  It is built from smaller objects (composition): the shuttle, the camera
//  that follows it, the stars and the space dust. Each frame it:
//    1. reads the keyboard and passes the controls to the shuttle,
//    2. updates every object,
//    3. draws the 3D scene, then the 2D readouts on top.
//
//  Milestone 3 adds the obstacles, the laser and the full HUD.
// =============================================================================

#include "camera/ChaseCamera.h"
#include "core/GameState.h"
#include "objects/Shuttle.h"
#include "world/SpaceDust.h"
#include "world/StarField.h"

class FlightState : public GameState
{
public:
    explicit FlightState(GameContext& context);

    void Update(float deltaSeconds) override;
    void Draw() const override;
    const char* Name() const override { return "FlightState"; }

private:
    ShuttleControls ReadControls() const;
    void DrawReadouts() const;

    // Members are built in this order. The camera needs the shuttle to exist
    // already (it follows it), so the shuttle MUST be declared first.
    Shuttle     m_shuttle;
    ChaseCamera m_camera;
    StarField   m_stars;
    SpaceDust   m_dust;

    float m_distance = 0.0f;  // world units travelled
};

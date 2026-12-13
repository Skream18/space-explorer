#pragma once
// =============================================================================
//  SpaceDust - faint specks that rush past the shuttle.
//
//  Distant stars never move, so on their own they give no sense of speed.
//  These nearby specks fly towards the camera at the shuttle's speed and are
//  drawn as short streaks (longer when faster), like rain past a car window.
//  When a speck passes behind the camera it is moved back to the far end and
//  reused, so no memory is allocated while the game runs.
// =============================================================================

#include <vector>

#include "raylib.h"
#include "util/Random.h"

class SpaceDust
{
public:
    explicit SpaceDust(int count = 300);

    void Update(float deltaSeconds, float forwardSpeed);
    void Draw() const;

private:
    Vector3 RandomSpot(float z);

    std::vector<Vector3> m_specks;
    float  m_streakLength = 0.0f;
    Random m_random;

    static constexpr float kNearZ = 25.0f;    // behind the camera: recycle
    static constexpr float kFarZ  = -400.0f;  // where specks start
};

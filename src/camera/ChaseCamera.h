#pragma once
// =============================================================================
//  ChaseCamera - follows the shuttle from behind and slightly above.
//
//  It does not stick rigidly to the shuttle: it eases after it with a small
//  delay, which makes movement feel smooth and shows off the banking. The
//  field of view widens while boosting, which makes speed feel faster.
//  AddShake() jolts the view (used when the shuttle is hit, milestone 3).
// =============================================================================

#include "camera/CameraController.h"
#include "util/Random.h"

class Shuttle;

class ChaseCamera : public CameraController
{
public:
    explicit ChaseCamera(const Shuttle& target);

    void Update(float deltaSeconds) override;
    const Camera3D& View() const override { return m_camera; }

    // 'amount' is roughly how far the view jumps, in world units.
    void AddShake(float amount);

private:
    const Shuttle& m_target;  // the camera only looks at the shuttle, never changes it
    Camera3D m_camera{};
    Vector3  m_smoothPosition{};  // where the camera is, before shake is added
    Vector3  m_smoothLookAt{};
    float    m_shake = 0.0f;
    Random   m_random;
};

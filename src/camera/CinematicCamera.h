#pragma once
// =============================================================================
//  CinematicCamera - a film-style camera for the launch. The script tells it
//  where to be ("shots"); it glides there smoothly, or cuts instantly. It can
//  shake, both briefly (a jolt) and continuously (engine rumble).
//
//  Like ChaseCamera it implements the CameraController interface.
// =============================================================================

#include "camera/CameraController.h"
#include "util/Random.h"

class CinematicCamera : public CameraController
{
public:
    CinematicCamera();

    // A shot is given RELATIVE to an 'anchor' (usually the rocket): the camera
    // sits at anchor + offset and looks at anchor + look. Only the offsets are
    // smoothed, so the camera keeps up with a fast rocket but still glides
    // gently from one shot to the next. Higher 'sharpness' = faster glide.
    void SetShot(Vector3 anchor, Vector3 offset, Vector3 look, float sharpness);
    // Jump straight to a shot.
    void Cut(Vector3 anchor, Vector3 offset, Vector3 look);

    void AddShake(float amount);
    void SetRumble(float amount) { m_rumble = amount; }

    void Update(float deltaSeconds) override;
    const Camera3D& View() const override { return m_camera; }

private:
    Camera3D m_camera{};
    Vector3 m_anchor{};
    Vector3 m_offset{};
    Vector3 m_look{};
    Vector3 m_wantedOffset{};
    Vector3 m_wantedLook{};
    float m_sharpness = 3.0f;
    float m_shake = 0.0f;
    float m_rumble = 0.0f;
    Random m_random;
};

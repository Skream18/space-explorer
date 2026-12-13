#include "objects/Sun.h"

#include "raymath.h"
#include "rlgl.h"

namespace
{
// Where the Sun appears: ahead, high on the right. (The light direction is a
// bit more to the side, so the shuttle's back is not left in shadow.)
const Vector3 kSkyDirection = {0.58f, 0.36f, -0.73f};
constexpr float kDistance = 2600.0f;
constexpr float kSize = 45.0f;
}

void Sun::SetCamera(const Camera3D& camera)
{
    m_camera = camera;
    m_position = Vector3Add(camera.position, Vector3Scale(Vector3Normalize(kSkyDirection), kDistance));
}

void Sun::Update(float deltaSeconds)
{
    m_spin += 2.0f * deltaSeconds;
}

void Sun::Draw() const
{
    DrawModelEx(m_library.SunBall().Get(), m_position, {0.0f, 1.0f, 0.0f}, m_spin, {kSize, kSize, kSize}, WHITE);

    rlDrawRenderBatchActive();
    rlDisableDepthMask();
    BeginBlendMode(BLEND_ADDITIVE);  // glow adds light to what is behind it
    DrawBillboard(m_camera, m_library.SunGlow(), m_position, kSize * 5.0f, WHITE);
    DrawBillboard(m_camera, m_library.SunGlow(), m_position, kSize * 14.0f, Color{255, 200, 140, 70});
    EndBlendMode();
    rlEnableDepthMask();
}

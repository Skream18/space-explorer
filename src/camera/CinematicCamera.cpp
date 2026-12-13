#include "camera/CinematicCamera.h"

#include <algorithm>

#include "raymath.h"
#include "util/MathUtils.h"

CinematicCamera::CinematicCamera()
{
    m_camera.up = {0.0f, 1.0f, 0.0f};
    m_camera.fovy = 55.0f;
    m_camera.projection = CAMERA_PERSPECTIVE;
}

void CinematicCamera::SetShot(Vector3 anchor, Vector3 offset, Vector3 look, float sharpness)
{
    m_anchor = anchor;
    m_wantedOffset = offset;
    m_wantedLook = look;
    m_sharpness = sharpness;
}

void CinematicCamera::Cut(Vector3 anchor, Vector3 offset, Vector3 look)
{
    m_anchor = anchor;
    m_offset = m_wantedOffset = offset;
    m_look = m_wantedLook = look;
}

void CinematicCamera::AddShake(float amount)
{
    m_shake = std::max(m_shake, amount);
}

void CinematicCamera::Update(float deltaSeconds)
{
    m_offset = MathUtils::Damp(m_offset, m_wantedOffset, m_sharpness, deltaSeconds);
    m_look = MathUtils::Damp(m_look, m_wantedLook, m_sharpness, deltaSeconds);
    m_shake = MathUtils::Damp(m_shake, 0.0f, 3.0f, deltaSeconds);

    const float amount = m_shake + m_rumble;
    const Vector3 jitter = {m_random.Range(-amount, amount), m_random.Range(-amount, amount),
                            m_random.Range(-amount, amount)};
    m_camera.position = Vector3Add(Vector3Add(m_anchor, m_offset), jitter);
    m_camera.target = Vector3Add(Vector3Add(m_anchor, m_look), Vector3Scale(jitter, 0.5f));
}

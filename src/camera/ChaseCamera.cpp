#include "camera/ChaseCamera.h"

#include <algorithm>  // std::max

#include "objects/Shuttle.h"
#include "raymath.h"
#include "util/MathUtils.h"

namespace
{
const Vector3 kOffset      = {0.0f, 3.2f, 13.0f};  // behind (+Z) and above the shuttle
const Vector3 kLookAhead   = {0.0f, 1.0f, -12.0f}; // look a little in front of it
constexpr float kFollowSharpness = 5.0f;           // lower = lazier camera
constexpr float kNormalFov = 60.0f;
constexpr float kBoostFov  = 74.0f;
constexpr float kShakeFade = 3.0f;  // how quickly the shake dies away
}  // namespace

ChaseCamera::ChaseCamera(const Shuttle& target)
    : m_target(target)
{
    // Start already in place, so the first frame does not swoop in.
    m_smoothPosition = Vector3Add(m_target.Position(), kOffset);
    m_smoothLookAt   = Vector3Add(m_target.Position(), kLookAhead);

    m_camera.position   = m_smoothPosition;
    m_camera.target     = m_smoothLookAt;
    m_camera.up         = {0.0f, 1.0f, 0.0f};
    m_camera.fovy       = kNormalFov;
    m_camera.projection = CAMERA_PERSPECTIVE;
}

void ChaseCamera::AddShake(float amount)
{
    m_shake = std::max(m_shake, amount);
}

void ChaseCamera::Update(float deltaSeconds)
{
    // Follow only part of the shuttle's sideways movement: the shuttle then
    // visibly moves across the screen instead of always being dead centre.
    Vector3 follow = m_target.Position();
    follow.x *= 0.6f;
    follow.y *= 0.6f;

    const Vector3 wantedPosition = Vector3Add(follow, kOffset);
    const Vector3 wantedLookAt   = Vector3Add(follow, kLookAhead);
    m_smoothPosition = MathUtils::Damp(m_smoothPosition, wantedPosition, kFollowSharpness, deltaSeconds);
    m_smoothLookAt   = MathUtils::Damp(m_smoothLookAt, wantedLookAt, kFollowSharpness, deltaSeconds);

    // Widen the view while boosting.
    const float wantedFov = m_target.IsBoosting() ? kBoostFov : kNormalFov;
    m_camera.fovy = MathUtils::Damp(m_camera.fovy, wantedFov, 3.0f, deltaSeconds);

    // Shake: a random offset that shrinks a little every frame.
    Vector3 jitter = {0.0f, 0.0f, 0.0f};
    if (m_shake > 0.001f)
    {
        jitter = {m_random.Range(-m_shake, m_shake), m_random.Range(-m_shake, m_shake), 0.0f};
        m_shake = MathUtils::Damp(m_shake, 0.0f, kShakeFade, deltaSeconds);
    }

    m_camera.position = Vector3Add(m_smoothPosition, jitter);
    m_camera.target   = Vector3Add(m_smoothLookAt, jitter);
}

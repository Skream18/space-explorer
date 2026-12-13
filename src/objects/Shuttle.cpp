#include "objects/Shuttle.h"

#include <algorithm>  // std::max, std::min
#include <cmath>      // std::sin

#include "core/ModelResource.h"
#include "raymath.h"
#include "rlgl.h"
#include "util/MathUtils.h"

namespace
{
// --- Handling. Change these numbers to change how the shuttle feels. ---
constexpr float kSideSpeed       = 20.0f;  // top sideways speed (units/second)
constexpr float kVerticalSpeed   = 14.0f;  // top up/down speed
constexpr float kSteerSharpness  = 3.0f;   // how quickly velocity follows the stick
constexpr float kCruiseSpeed     = 90.0f;  // forward speed, normal
constexpr float kBoostSpeed      = 170.0f; // forward speed, boosting
constexpr float kSpeedSharpness  = 1.5f;
constexpr float kBoostDrain      = 0.35f;  // meter used per second while boosting
constexpr float kBoostRecharge   = 0.15f;  // meter regained per second otherwise
constexpr float kMaxRollDegrees  = 35.0f;  // bank angle at full sideways speed
constexpr float kMaxPitchDegrees = 12.0f;  // nose tilt at full vertical speed
constexpr float kTiltSharpness   = 6.0f;

// Colours for the procedural shuttle.
const Color kHullWhite   = {232, 232, 228, 255};
const Color kTileBlack   = {28, 28, 30, 255};
const Color kNozzleGrey  = {70, 70, 76, 255};

// Where the three main engines are fixed to the back of the shuttle, in the
// shuttle's own space (nose points to -Z, up is +Y). These match the engine
// openings in the NASA model; the fallback shuttle is built to match too.
const Vector3 kEngineMounts[] = {
    {0.0f, 0.32f, 3.0f},    // top centre engine
    {-0.3f, -0.2f, 3.0f},   // lower left
    {0.3f, -0.2f, 3.0f},    // lower right
};
constexpr float kBellLength = 0.5f;  // engine bell, from mount to exhaust
constexpr float kBellRadius = 0.22f; // radius at the wide (exhaust) end
constexpr float kFlameRate = 220.0f; // particles per second, per engine

Vector3 Exhaust(int engine)
{
    const Vector3 mount = kEngineMounts[engine];
    return {mount.x, mount.y, mount.z + kBellLength};
}

// The hot blue-white core, and the orange flame around it.
const ParticleStyle kCore  = {{210, 230, 255, 200}, {255, 170, 70, 0}, 0.42f, 0.12f, 0.06f, 0.10f, 0.3f, true};
const ParticleStyle kFlame = {{255, 170, 60, 110}, {200, 50, 10, 0}, 0.55f, 0.15f, 0.12f, 0.20f, 0.7f, true};

// The NASA model's tall tail fin makes its bounding box taller than the body,
// so after centring, the body sits low. This lifts it back to the middle.
constexpr float kModelLift = 0.75f;

// The NASA file is "Z-up" with the nose along the X axis. This flag says which
// end of the X axis the nose is on; flip it if the shuttle appears backwards.
constexpr bool kModelNoseAlongPositiveX = true;

// Draws a triangle visible from both sides, with a different colour on each
// side (white on top, black underneath, like the real shuttle's wings).
void DrawTwoSidedTriangle(Vector3 a, Vector3 b, Vector3 c, Color front, Color back)
{
    DrawTriangle3D(a, b, c, front);
    DrawTriangle3D(a, c, b, back);  // reversed order = the other side
}
}  // namespace

Shuttle::Shuttle(const ModelResource* model, const Texture2D& softDot)
    : m_exhaust(softDot, 500)  // listed in the same order as in Shuttle.h
    , m_engines{{Exhaust(0), kFlameRate}, {Exhaust(1), kFlameRate}, {Exhaust(2), kFlameRate}}
    , m_model(model)
{
    m_radius = 2.2f;  // a collision sphere around the fuselage (not the wing tips)
    m_forwardSpeed = kCruiseSpeed;

    if (m_model != nullptr)
    {
        // Work out a matrix that turns the NASA model the way our game expects:
        // centred on the origin, nose to -Z, up to +Y, kLength long.
        const BoundingBox box = m_model->Bounds();
        const Vector3 centre = Vector3Scale(Vector3Add(box.min, box.max), 0.5f);
        const float rawLength = box.max.x - box.min.x;  // the model's long axis is X

        const Matrix moveToOrigin = MatrixTranslate(-centre.x, -centre.y, -centre.z);
        const Matrix zUpToYUp     = MatrixRotateX(-90.0f * MathUtils::kDegToRad);
        const Matrix noseForward  = MatrixRotateY((kModelNoseAlongPositiveX ? 90.0f : -90.0f) *
                                                  MathUtils::kDegToRad);
        const float  scale        = kLength / rawLength;

        // raymath's MatrixMultiply(a, b) means "do a, then b".
        m_modelFix = MatrixMultiply(moveToOrigin, zUpToYUp);
        m_modelFix = MatrixMultiply(m_modelFix, noseForward);
        m_modelFix = MatrixMultiply(m_modelFix, MatrixScale(scale, scale, scale));
        m_modelFix = MatrixMultiply(m_modelFix, MatrixTranslate(0.0f, kModelLift, 0.0f));
    }
}

void Shuttle::Update(float deltaSeconds)
{
    if (m_scripted)
    {
        UpdateExhaust(deltaSeconds);
        return;
    }

    UpdateBoost(deltaSeconds);
    UpdateSteering(deltaSeconds);
    UpdateExhaust(deltaSeconds);

    m_invulnerable = std::max(0.0f, m_invulnerable - deltaSeconds);
    m_cannon.Update(deltaSeconds, m_controls.fire && !IsDestroyed(), m_position);
}

void Shuttle::UpdateExhaust(float deltaSeconds)
{
    m_exhaust.Update(deltaSeconds, {0.0f, 0.0f, 0.0f});

    // Boosting throws the particles out faster, so the flame stretches.
    const float speed = m_boosting ? 22.0f : 11.0f;
    for (int i = 0; i < 3 && m_enginesOn; ++i)
    {
        m_engines[i].Update(deltaSeconds, m_exhaust, {0.0f, 0.0f, speed}, kFlame);
        m_exhaust.Emit(Exhaust(i), {0.0f, 0.0f, speed * 0.7f}, kCore);
    }
}

void Shuttle::UpdateBoost(float deltaSeconds)
{
    // Once the meter runs empty, boost is locked until it has refilled
    // completely. (Without the lock, the meter would refill a tiny bit each
    // frame and boosting could carry on for ever.)
    m_boosting = m_controls.boost && !m_boostLocked;

    if (m_boosting)
    {
        m_boost = std::max(0.0f, m_boost - kBoostDrain * deltaSeconds);
        if (m_boost <= 0.0f)
        {
            m_boostLocked = true;
            m_boosting = false;
        }
    }
    else
    {
        m_boost = std::min(1.0f, m_boost + kBoostRecharge * deltaSeconds);
        if (m_boost >= 1.0f) m_boostLocked = false;
    }

    const float targetSpeed = (m_boosting ? kBoostSpeed : kCruiseSpeed) * m_speedScale;
    m_forwardSpeed = MathUtils::Damp(m_forwardSpeed, targetSpeed, kSpeedSharpness, deltaSeconds);
}

void Shuttle::UpdateSteering(float deltaSeconds)
{
    // 1. The stick sets the velocity we WANT...
    const Vector3 wanted = {m_controls.horizontal * kSideSpeed,
                            m_controls.vertical * kVerticalSpeed, 0.0f};

    // 2. ...and the real velocity eases towards it (this is the inertia).
    m_velocity = MathUtils::Damp(m_velocity, wanted, kSteerSharpness, deltaSeconds);

    // 3. Move. (distance = speed x time)
    m_position = Vector3Add(m_position, Vector3Scale(m_velocity, deltaSeconds));

    // 4. Keep inside the play area. Hitting the edge also stops movement that way.
    if (std::abs(m_position.x) > kAreaHalfWidth)
    {
        m_position.x = Clamp(m_position.x, -kAreaHalfWidth, kAreaHalfWidth);
        m_velocity.x = 0.0f;
    }
    if (std::abs(m_position.y) > kAreaHalfHeight)
    {
        m_position.y = Clamp(m_position.y, -kAreaHalfHeight, kAreaHalfHeight);
        m_velocity.y = 0.0f;
    }

    // 5. Tilt the model to match: bank into turns, nose up when climbing.
    //    (Moving right means a negative roll, i.e. the right wing dips.)
    const float targetRoll  = -(m_velocity.x / kSideSpeed) * kMaxRollDegrees;
    const float targetPitch = (m_velocity.y / kVerticalSpeed) * kMaxPitchDegrees;
    m_rollDegrees  = MathUtils::Damp(m_rollDegrees, targetRoll, kTiltSharpness, deltaSeconds);
    m_pitchDegrees = MathUtils::Damp(m_pitchDegrees, targetPitch, kTiltSharpness, deltaSeconds);
}

void Shuttle::TakeDamage(float amount)
{
    m_health = std::max(0.0f, m_health - amount);
    m_invulnerable = 1.2f;
}

Matrix Shuttle::WorldTransform() const
{
    const Matrix rotation = MatrixRotateXYZ({m_pitchDegrees * MathUtils::kDegToRad, 0.0f,
                                             m_rollDegrees * MathUtils::kDegToRad});
    // Order: steering tilt, then the scripted orientation, then move into place.
    return MatrixMultiply(MatrixMultiply(rotation, m_orientation),
                          MatrixTranslate(m_position.x, m_position.y, m_position.z));
}

void Shuttle::Draw() const
{
    m_cannon.Draw();

    // A destroyed shuttle vanishes; a freshly hit one blinks.
    const bool blinkedOff = IsInvulnerable() && static_cast<int>(m_invulnerable * 12.0f) % 2 == 0;
    if (IsDestroyed() || blinkedOff)
    {
        return;
    }

    if (m_model != nullptr)
    {
        DrawModel();
    }
    else
    {
        DrawProceduralShuttle();
    }
    DrawEngines();
}

void Shuttle::DrawModel() const
{
    // 'Model' is a small struct of pointers to data on the graphics card.
    // Copying the struct does NOT copy that data; it just lets us draw the same
    // model with our own transform, without changing the shared original.
    Model view = m_model->Get();
    view.transform = MatrixMultiply(m_modelFix, WorldTransform());
    ::DrawModel(view, {0.0f, 0.0f, 0.0f}, 1.0f, WHITE);  // '::' = raylib's function, not ours
}

void Shuttle::DrawProceduralShuttle() const
{
    // Everything below is drawn in the shuttle's own space (nose at -Z, up +Y)
    // and then moved/rotated by the world transform.
    rlPushMatrix();
    rlMultMatrixf(MatrixToFloat(WorldTransform()));

    // Fuselage, nose cone and the black heat-shield underside.
    DrawCylinderEx({0.0f, 0.0f, 3.0f}, {0.0f, 0.0f, -2.6f}, 0.62f, 0.62f, 20, kHullWhite);
    DrawCylinderEx({0.0f, 0.0f, -2.6f}, {0.0f, -0.12f, -4.0f}, 0.62f, 0.12f, 20, kHullWhite);
    DrawCube({0.0f, -0.42f, 0.0f}, 1.05f, 0.28f, 5.9f, kTileBlack);

    // Cockpit windows: a dark band near the nose.
    DrawCube({0.0f, 0.38f, -2.35f}, 0.7f, 0.18f, 0.35f, kTileBlack);

    // Cargo bay door outline on top.
    const Color bayLine = {170, 170, 170, 255};
    DrawLine3D({-0.35f, 0.63f, -1.8f}, {-0.35f, 0.63f, 3.0f}, bayLine);
    DrawLine3D({0.35f, 0.63f, -1.8f}, {0.35f, 0.63f, 3.0f}, bayLine);
    DrawLine3D({0.0f, 0.65f, -1.8f}, {0.0f, 0.65f, 3.0f}, bayLine);

    // Delta wings (white on top, black below).
    const float wingY = -0.3f;
    DrawTwoSidedTriangle({-0.5f, wingY, -1.8f}, {-3.4f, wingY, 2.7f}, {-0.5f, wingY, 2.9f},
                         kHullWhite, kTileBlack);
    DrawTwoSidedTriangle({0.5f, wingY, -1.8f}, {0.5f, wingY, 2.9f}, {3.4f, wingY, 2.7f},
                         kHullWhite, kTileBlack);

    // Tail fin.
    DrawTwoSidedTriangle({0.0f, 0.55f, 0.9f}, {0.0f, 0.55f, 3.0f}, {0.0f, 2.7f, 3.3f},
                         kHullWhite, kHullWhite);

    rlPopMatrix();
}

void Shuttle::DrawEngines() const
{
    rlPushMatrix();
    rlMultMatrixf(MatrixToFloat(WorldTransform()));

    // 1. The three engine bells: grey cones, narrow at the mount, wide at the back.
    for (const Vector3& mount : kEngineMounts)
    {
        const Vector3 exhaust = {mount.x, mount.y, mount.z + kBellLength};
        DrawCylinderEx(mount, exhaust, kBellRadius * 0.55f, kBellRadius, 14, kNozzleGrey);
    }

    rlPopMatrix();

    // 2. The flames: particles that move with the shuttle.
    m_exhaust.Draw(WorldTransform());
}

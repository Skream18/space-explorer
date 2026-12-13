#include "world/LaunchSequence.h"

#include <algorithm>
#include <cmath>

#include "raymath.h"

namespace
{
// 0 -> 1 with a gentle start and end.
float SmoothStep(float from, float to, float value)
{
    const float t = Clamp((value - from) / (to - from), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

// Speed after 's' seconds of flight: slow at first, then faster and faster.
float SpeedAfter(float s)
{
    return 4.0f * s + 0.15f * s * s;
}
}  // namespace

void LaunchSequence::Update(float deltaSeconds)
{
    m_previous = m_time;
    m_time += deltaSeconds;
    if (m_time < kLiftoff) return;  // still on the pad

    // Engines stop at tank separation; after that it coasts at a steady speed.
    const float flying = std::min(m_time, kTankSeparation) - kLiftoff;
    m_speed = SpeedAfter(flying);

    // "Roll program": straight up at first, then lean over towards level flight.
    m_pitch = 90.0f * (1.0f - SmoothStep(16.0f, 31.0f, m_time));

    m_position = Vector3Add(m_position, Vector3Scale(Direction(), m_speed * deltaSeconds));
}

Vector3 LaunchSequence::Direction() const
{
    const float angle = m_pitch * DEG2RAD;
    return {0.0f, std::sin(angle), -std::cos(angle)};  // downrange is -Z
}

Vector3 LaunchSequence::Velocity() const
{
    return Vector3Scale(Direction(), m_speed);
}

LaunchSequence::Phase LaunchSequence::CurrentPhase() const
{
    if (m_time < kIgnition) return Phase::Pad;
    if (m_time < kLiftoff) return Phase::Ignition;
    if (m_time < kAscent) return Phase::Liftoff;
    if (m_time < kBoosterSeparation) return Phase::Ascent;
    if (m_time < kTankSeparation) return Phase::BoosterSeparation;
    if (m_time < kOrbit) return Phase::TankSeparation;
    return Phase::Orbit;
}

const char* LaunchSequence::PhaseName() const
{
    switch (CurrentPhase())
    {
    case Phase::Pad: return "COUNTDOWN";
    case Phase::Ignition: return "MAIN ENGINE START";
    case Phase::Liftoff: return "LIFTOFF";
    case Phase::Ascent: return "ASCENT";
    case Phase::BoosterSeparation: return "BOOSTER SEPARATION";
    case Phase::TankSeparation: return "EXTERNAL TANK SEPARATION";
    case Phase::Orbit: return "ORBIT";
    }
    return "";
}

int LaunchSequence::Countdown() const
{
    const float left = (kLiftoff - m_time) * 10.0f / kLiftoff;
    return std::clamp(static_cast<int>(std::ceil(left)), 0, 10);
}

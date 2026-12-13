#pragma once
// =============================================================================
//  LaunchSequence - the script of the launch, as a timeline.
//
//  It knows what time it is, which phase we are in, and where the shuttle
//  stack is and which way it points. It does not draw anything: LaunchState
//  reads this timeline and shows it. (Keeping the "what happens when" apart
//  from the "how it looks" makes both easier to change.)
// =============================================================================

#include "raylib.h"

class LaunchSequence
{
public:
    enum class Phase
    {
        Pad,                // 0-6 s: countdown on the pad
        Ignition,           // 6-8 s: main engines start
        Liftoff,            // 8-18 s
        Ascent,             // 18-27 s: tilts over and climbs
        BoosterSeparation,  // 27-32 s
        TankSeparation,     // 32-34 s: main engines stop, tank falls away
        Orbit               // 34-40 s
    };

    // When each phase starts (seconds).
    static constexpr float kIgnition = 6.0f;
    static constexpr float kLiftoff = 8.0f;
    static constexpr float kAscent = 18.0f;
    static constexpr float kBoosterSeparation = 27.0f;
    static constexpr float kTankSeparation = 32.0f;
    static constexpr float kOrbit = 34.0f;
    static constexpr float kEnd = 40.0f;

    // Height of the stack's centre when it stands on the pad.
    static constexpr float kPadHeight = 4.8f;

    void Update(float deltaSeconds);

    float Time() const { return m_time; }
    Phase CurrentPhase() const;
    const char* PhaseName() const;
    bool IsFinished() const { return m_time >= kEnd; }

    // True only in the one frame in which the clock passes 'moment'.
    bool Crossed(float moment) const { return m_previous < moment && m_time >= moment; }

    // T-minus seconds shown on screen: 10 at the start, 0 at liftoff.
    int Countdown() const;

    Vector3 Position() const { return m_position; }
    Vector3 Direction() const;               // which way the nose points
    Vector3 Velocity() const;
    float   Speed() const { return m_speed; }
    float   PitchDegrees() const { return m_pitch; }  // 90 = straight up, 0 = level
    float   Altitude() const { return m_position.y - kPadHeight; }

private:
    float   m_time = 0.0f;
    float   m_previous = 0.0f;
    Vector3 m_position{0.0f, kPadHeight, 0.0f};
    float   m_speed = 0.0f;
    float   m_pitch = 90.0f;
};

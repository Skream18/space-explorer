#pragma once
// =============================================================================
//  ParticleEmitter - a tap that pours particles into a ParticleSystem at a
//  steady rate, e.g. one engine nozzle.
// =============================================================================

#include "fx/ParticleSystem.h"

class ParticleEmitter
{
public:
    ParticleEmitter(Vector3 position, float particlesPerSecond)
        : m_position(position), m_rate(particlesPerSecond) {}

    void SetPosition(Vector3 position) { m_position = position; }
    void Update(float deltaSeconds, ParticleSystem& system, Vector3 velocity, const ParticleStyle& style);

private:
    Vector3 m_position;
    float m_rate;
    float m_owed = 0.0f;  // fraction of a particle carried to the next frame
};

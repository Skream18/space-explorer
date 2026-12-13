#include "fx/ParticleEmitter.h"

#include "raymath.h"

void ParticleEmitter::Update(float deltaSeconds, ParticleSystem& system, Vector3 velocity,
                             const ParticleStyle& style)
{
    m_owed += m_rate * deltaSeconds;
    const int count = static_cast<int>(m_owed);
    m_owed -= static_cast<float>(count);

    for (int i = 0; i < count; ++i)
    {
        // Spread this frame's particles along the path, so there are no clumps.
        const float ahead = deltaSeconds * static_cast<float>(i) / static_cast<float>(count);
        system.Emit(Vector3Add(m_position, Vector3Scale(velocity, ahead)), velocity, style);
    }
}

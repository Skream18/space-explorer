#include "fx/ParticleSystem.h"

#include <algorithm>

#include "raymath.h"

void ParticleSystem::Burst(Vector3 position, Color color, int count, float speed)
{
    for (int i = 0; i < count; ++i)
    {
        Particle& p = m_particles[m_next];
        m_next = (m_next + 1) % m_particles.size();
        p.position = position;
        p.velocity = {m_random.Range(-speed, speed), m_random.Range(-speed, speed),
                      m_random.Range(-speed, speed)};
        p.color = color;
        p.life = m_random.Range(0.3f, 0.9f);
    }
}

void ParticleSystem::Update(float deltaSeconds, float worldSpeed)
{
    for (Particle& p : m_particles)
    {
        if (p.life <= 0.0f) continue;
        p.life -= deltaSeconds;
        p.position = Vector3Add(p.position, Vector3Scale(p.velocity, deltaSeconds));
        p.position.z += worldSpeed * 0.3f * deltaSeconds;
    }
}

void ParticleSystem::Draw() const
{
    for (const Particle& p : m_particles)
    {
        if (p.life <= 0.0f) continue;
        const float size = 0.12f + 0.25f * std::min(p.life, 1.0f);
        DrawCube(p.position, size, size, size, Fade(p.color, std::min(1.0f, p.life * 2.0f)));
    }
}

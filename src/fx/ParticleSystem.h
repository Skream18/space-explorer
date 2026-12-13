#pragma once
// =============================================================================
//  ParticleSystem - short-lived sparks for hits and explosions.
//
//  A fixed array of particles is reused forever (no memory allocation while
//  playing). Milestone 5 adds engine exhaust and richer explosions.
// =============================================================================

#include <array>
#include <cstddef>

#include "raylib.h"
#include "util/Random.h"

class ParticleSystem
{
public:
    void Burst(Vector3 position, Color color, int count, float speed);
    void Update(float deltaSeconds, float worldSpeed);
    void Draw() const;

private:
    struct Particle
    {
        Vector3 position{};
        Vector3 velocity{};
        Color   color{};
        float   life = 0.0f;  // seconds left; 0 = free to reuse
    };

    std::array<Particle, 600> m_particles{};
    std::size_t m_next = 0;  // oldest slot gets overwritten first
    Random m_random;
};

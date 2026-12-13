#pragma once
// =============================================================================
//  ParticleSystem - many small, short-lived soft dots that together look like
//  fire, smoke and sparks.
//
//  All particles live in one array that is allocated once and reused forever
//  (object pooling): nothing is created or destroyed while the game is running.
// =============================================================================

#include <cstddef>
#include <vector>

#include "raylib.h"
#include "util/Random.h"

// How one kind of particle looks and behaves over its life.
struct ParticleStyle
{
    Color startColor{255, 255, 255, 255};
    Color endColor{255, 255, 255, 0};  // colours blend from start to end
    float startSize = 0.5f;
    float endSize = 0.1f;
    float minLife = 0.3f;  // seconds
    float maxLife = 0.6f;
    float spread = 0.0f;   // random speed added in every direction
    bool  glow = true;     // true: adds light (fire). false: covers (smoke)
};

class ParticleSystem
{
public:
    // 'dot' is a soft round texture; 'capacity' is the most particles alive at once.
    ParticleSystem(const Texture2D& dot, std::size_t capacity);

    void Emit(Vector3 position, Vector3 velocity, const ParticleStyle& style);
    void Update(float deltaSeconds, Vector3 drift);

    // 'transform' moves all particles, e.g. exhaust that sticks to the shuttle.
    void Draw() const;
    void Draw(const Matrix& transform) const;

private:
    struct Particle
    {
        Vector3 position{};
        Vector3 velocity{};
        ParticleStyle style{};
        float age = 0.0f;
        float life = 0.0f;  // 0 = free to reuse
    };

    void DrawPass(const Matrix& transform, bool glow) const;

    const Texture2D& m_dot;
    std::vector<Particle> m_particles;
    std::size_t m_next = 0;  // the oldest slot is overwritten first
    Random m_random;
};

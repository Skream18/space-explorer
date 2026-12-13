#include "fx/Effects.h"

namespace
{
void Burst(ParticleSystem& system, Vector3 position, const ParticleStyle& style, int count)
{
    for (int i = 0; i < count; ++i) system.Emit(position, {0.0f, 0.0f, 0.0f}, style);
}

//                          start colour          end colour        sizes        life       spread glow
const ParticleStyle kSpark = {{255, 245, 200, 255}, {255, 130, 40, 0}, 0.45f, 0.1f, 0.15f, 0.5f, 22.0f, true};
}

void Effects::Sparks(ParticleSystem& system, Vector3 position)
{
    Burst(system, position, kSpark, 14);
}

void Effects::Break(ParticleSystem& system, Vector3 position, Color debris, float size)
{
    const Color faded = {debris.r, debris.g, debris.b, 0};
    Burst(system, position, {{255, 220, 150, 230}, {200, 60, 10, 0}, size * 1.8f, size * 3.0f, 0.15f, 0.35f, 2.0f, true}, 5);
    Burst(system, position, {debris, faded, size * 0.35f, size * 0.15f, 0.5f, 1.1f, 14.0f, false}, 35);
    Burst(system, position, {{120, 112, 105, 150}, {60, 58, 55, 0}, size, size * 3.0f, 0.6f, 1.2f, 4.0f, false}, 10);
    Burst(system, position, kSpark, 25);
}

void Effects::Explosion(ParticleSystem& system, Vector3 position)
{
    Burst(system, position, {{255, 245, 210, 200}, {255, 120, 20, 0}, 3.0f, 7.0f, 0.15f, 0.3f, 1.0f, true}, 3);
    Burst(system, position, {{255, 165, 55, 120}, {140, 30, 5, 0}, 1.2f, 2.8f, 0.4f, 1.1f, 9.0f, true}, 55);
    Burst(system, position, {{90, 85, 80, 170}, {40, 40, 40, 0}, 1.5f, 4.0f, 1.0f, 1.8f, 6.0f, false}, 40);
    Burst(system, position, {{235, 235, 230, 255}, {120, 120, 120, 0}, 0.5f, 0.25f, 0.8f, 1.7f, 18.0f, false}, 60);
    Burst(system, position, kSpark, 90);
}

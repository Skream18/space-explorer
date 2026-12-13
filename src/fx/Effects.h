#pragma once
// Effects - ready-made bursts built out of particles.

#include "fx/ParticleSystem.h"

namespace Effects
{
void Sparks(ParticleSystem& system, Vector3 position);                    // a laser hit
void Break(ParticleSystem& system, Vector3 position, Color debris, float size);  // destroyed
void Explosion(ParticleSystem& system, Vector3 position);                 // the shuttle
}

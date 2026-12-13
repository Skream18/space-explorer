#pragma once
// PlanetMeshFactory - smooth spheres and flat rings with correct texture mapping.

#include "raylib.h"

namespace PlanetMeshFactory
{
Mesh Sphere(int rings, int slices);                            // radius 1
Mesh Ring(float innerRadius, float outerRadius, int slices);   // flat, in X-Z
}

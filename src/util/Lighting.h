#pragma once
// The one direction sunlight comes from, shared by every shader so that all
// objects are lit the same way (from the upper right, slightly behind).

#include "raylib.h"

namespace Lighting
{
constexpr Vector3 kSunDirection = {0.74f, 0.50f, 0.45f};
}

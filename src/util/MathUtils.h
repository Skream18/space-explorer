#pragma once
// =============================================================================
//  MathUtils - small maths helpers used all over the game.
// =============================================================================

#include <cmath>

#include "raylib.h"

namespace MathUtils
{
constexpr float kPi = 3.14159265358979f;
constexpr float kDegToRad = kPi / 180.0f;

// "Damp" moves 'current' smoothly towards 'target'. Higher 'sharpness' = faster.
// Unlike a plain lerp, it behaves the same at 30 FPS and at 144 FPS, because it
// takes the frame time into account. This is what gives the shuttle its
// smooth, weighty feel (inertia) instead of snapping instantly.
inline float Damp(float current, float target, float sharpness, float deltaSeconds)
{
    return current + (target - current) * (1.0f - std::exp(-sharpness * deltaSeconds));
}

inline Vector3 Damp(Vector3 current, Vector3 target, float sharpness, float deltaSeconds)
{
    return {Damp(current.x, target.x, sharpness, deltaSeconds),
            Damp(current.y, target.y, sharpness, deltaSeconds),
            Damp(current.z, target.z, sharpness, deltaSeconds)};
}
}  // namespace MathUtils

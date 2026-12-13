#pragma once
// =============================================================================
//  StarField - thousands of distant stars around the player.
//
//  The stars sit on a huge imaginary sphere that is always centred on the
//  camera. That makes them behave like real stars: you can turn to see
//  different ones, but flying forward never brings you closer to them.
//  Each star has its own brightness, size and a slight colour tint (some a
//  little blue, some a little yellow) - generated in code, not a texture.
// =============================================================================

#include <vector>

#include "raylib.h"

class StarField
{
public:
    explicit StarField(int starCount = 4000);

    // Draw FIRST, before anything else in the 3D scene: stars never hide
    // anything, they are only the background.
    // 'brightness' 0..1 fades the stars, e.g. while the sky is still blue.
    void Draw(const Camera3D& camera, float brightness = 1.0f) const;

private:
    struct Star
    {
        Vector3 direction;  // a point on a sphere of radius 1
        float   size;
        Color   color;
    };

    std::vector<Star> m_stars;

    static constexpr float kDistance = 1500.0f;  // radius of the star sphere
};

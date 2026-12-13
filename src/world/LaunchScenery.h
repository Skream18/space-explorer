#pragma once
// =============================================================================
//  LaunchScenery - the countryside around the launch pad, built in code:
//  forests, roads, a winding river, lakes, a ring of mountains and clouds.
//
//  Everything is placed once, at random (but the same every time, thanks to a
//  fixed seed), and stored in simple lists. Drawing just walks the lists.
// =============================================================================

#include <vector>

#include "raylib.h"

class LaunchScenery
{
public:
    LaunchScenery();

    void DrawGround() const;                                       // solid things
    void DrawClouds(const Camera3D& camera, const Texture2D& softDot) const;  // see-through, draw last

private:
    struct Tree { Vector3 base; float height; Color leaves; };
    struct Lake { Vector3 centre; float radius; };
    struct Mountain { Vector3 base; float radius; float height; Color rock; };
    struct Puff { Vector3 position; float size; unsigned char alpha; };

    // A flat strip along a path (used for the river and the roads).
    static void DrawStrip(const std::vector<Vector3>& path, float width, float height, Color color);

    std::vector<Tree> m_trees;
    std::vector<Lake> m_lakes;
    std::vector<Mountain> m_mountains;
    std::vector<Puff> m_clouds;
    std::vector<Vector3> m_river;
    std::vector<std::vector<Vector3>> m_roads;
};

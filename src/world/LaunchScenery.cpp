#include "world/LaunchScenery.h"

#include <cmath>

#include "raymath.h"
#include "rlgl.h"
#include "util/Random.h"

namespace
{
constexpr float kGroundRadius = 600.0f;   // matches the land disc in LaunchState
constexpr float kPadClearance = 45.0f;     // keep trees away from the pad

bool NearPad(Vector3 p) { return Vector2Length({p.x, p.z}) < kPadClearance; }
}  // namespace

LaunchScenery::LaunchScenery()
{
    Random random(2024);  // fixed seed: the same landscape every launch

    // A river snaking across the land, well away from the pad.
    for (float x = -kGroundRadius; x <= kGroundRadius; x += 20.0f)
    {
        m_river.push_back({x, 0.03f, -140.0f + 45.0f * std::sin(x * 0.012f) + 20.0f * std::sin(x * 0.031f)});
    }

    // Roads: one from the pad out to the right, one crossing it far off.
    m_roads.push_back({{14.0f, 0.04f, 0.0f}, {120.0f, 0.04f, 10.0f}, {260.0f, 0.04f, 60.0f}, {520.0f, 0.04f, 90.0f}});
    m_roads.push_back({{180.0f, 0.045f, -400.0f}, {200.0f, 0.045f, -100.0f}, {190.0f, 0.045f, 150.0f}, {230.0f, 0.045f, 450.0f}});
    m_roads.push_back({{-14.0f, 0.04f, 0.0f}, {-200.0f, 0.04f, 30.0f}, {-450.0f, 0.04f, -20.0f}});

    // Lakes.
    for (int i = 0; i < 7; ++i)
    {
        const float angle = random.Range(0.0f, 2.0f * PI);
        const float distance = random.Range(90.0f, 420.0f);
        m_lakes.push_back({{std::cos(angle) * distance, 0.02f, std::sin(angle) * distance}, random.Range(14.0f, 45.0f)});
    }

    // Forests: clumps of trees, skipping the pad and the lakes.
    for (int clump = 0; clump < 45; ++clump)
    {
        const float angle = random.Range(0.0f, 2.0f * PI);
        const float distance = random.Range(55.0f, 430.0f);
        const Vector3 centre = {std::cos(angle) * distance, 0.0f, std::sin(angle) * distance};
        for (int i = 0; i < 16; ++i)
        {
            const Vector3 base = {centre.x + random.Range(-25.0f, 25.0f), 0.0f, centre.z + random.Range(-25.0f, 25.0f)};
            bool inLake = false;
            for (const Lake& lake : m_lakes)
                if (Vector2Distance({base.x, base.z}, {lake.centre.x, lake.centre.z}) < lake.radius) inLake = true;
            if (inLake || NearPad(base)) continue;

            const auto green = static_cast<unsigned char>(random.Range(80.0f, 125.0f));
            m_trees.push_back({base, random.Range(4.0f, 8.0f), Color{30, green, 40, 255}});
        }
    }

    // A ring of mountains near the edge of the land.
    for (int i = 0; i < 26; ++i)
    {
        const float angle = 2.0f * PI * static_cast<float>(i) / 26.0f + random.Range(-0.08f, 0.08f);
        const float distance = random.Range(470.0f, 560.0f);
        const auto grey = static_cast<unsigned char>(random.Range(85.0f, 120.0f));
        m_mountains.push_back({{std::cos(angle) * distance, 0.0f, std::sin(angle) * distance},
                               random.Range(45.0f, 90.0f), random.Range(35.0f, 120.0f),
                               Color{grey, static_cast<unsigned char>(grey + 8), grey, 255}});
    }

    // Clouds: each one is a bunch of soft puffs.
    for (int cloud = 0; cloud < 45; ++cloud)
    {
        const float angle = random.Range(0.0f, 2.0f * PI);
        const float distance = random.Range(60.0f, 650.0f);
        const Vector3 centre = {std::cos(angle) * distance, random.Range(90.0f, 260.0f), std::sin(angle) * distance};
        for (int i = 0; i < 9; ++i)
        {
            m_clouds.push_back({{centre.x + random.Range(-30.0f, 30.0f), centre.y + random.Range(-5.0f, 8.0f),
                                 centre.z + random.Range(-18.0f, 18.0f)},
                                random.Range(25.0f, 50.0f), static_cast<unsigned char>(random.Range(110.0f, 190.0f))});
        }
    }
}

void LaunchScenery::DrawStrip(const std::vector<Vector3>& path, float width, float height, Color color)
{
    // For each piece of the path, a flat four-cornered shape as wide as 'width'.
    rlBegin(RL_QUADS);
    rlColor4ub(color.r, color.g, color.b, color.a);
    for (std::size_t i = 0; i + 1 < path.size(); ++i)
    {
        const Vector3 a = path[i];
        const Vector3 b = path[i + 1];
        const Vector3 along = Vector3Normalize(Vector3Subtract(b, a));
        const Vector3 side = Vector3Scale({-along.z, 0.0f, along.x}, width * 0.5f);
        rlVertex3f(a.x - side.x, height, a.z - side.z);
        rlVertex3f(a.x + side.x, height, a.z + side.z);
        rlVertex3f(b.x + side.x, height, b.z + side.z);
        rlVertex3f(b.x - side.x, height, b.z - side.z);
    }
    rlEnd();
}

void LaunchScenery::DrawGround() const
{
    rlDisableBackfaceCulling();  // flat shapes, visible whichever way they were wound
    for (const Lake& lake : m_lakes)
        DrawCylinder(lake.centre, lake.radius, lake.radius, 0.01f, 28, Color{48, 96, 150, 255});
    DrawStrip(m_river, 10.0f, 0.03f, Color{52, 104, 160, 255});
    for (const auto& road : m_roads) DrawStrip(road, 4.0f, 0.05f, Color{70, 70, 72, 255});
    rlDrawRenderBatchActive();
    rlEnableBackfaceCulling();

    for (const Tree& tree : m_trees)
    {
        const Vector3 base = tree.base;
        DrawCylinder(base, 0.25f, 0.25f, tree.height * 0.35f, 5, Color{90, 62, 40, 255});  // trunk
        DrawCylinder({base.x, base.y + tree.height * 0.25f, base.z}, 0.0f, tree.height * 0.3f,
                     tree.height * 0.75f, 7, tree.leaves);  // leaves (a cone)
    }

    for (const Mountain& m : m_mountains)
    {
        DrawCylinder(m.base, 0.0f, m.radius, m.height, 9, m.rock);
        if (m.height > 80.0f)  // snow on the tallest peaks
        {
            const float snow = 0.25f;
            DrawCylinder({m.base.x, m.base.y + m.height * (1.0f - snow), m.base.z}, 0.0f, m.radius * snow,
                         m.height * snow + 0.3f, 9, Color{235, 238, 242, 255});
        }
    }
}

void LaunchScenery::DrawClouds(const Camera3D& camera, const Texture2D& softDot) const
{
    rlDrawRenderBatchActive();
    rlDisableDepthMask();  // see-through puffs must not hide each other
    for (const Puff& puff : m_clouds)
    {
        DrawBillboard(camera, softDot, puff.position, puff.size, Color{255, 255, 255, puff.alpha});
    }
    rlDrawRenderBatchActive();
    rlEnableDepthMask();
}

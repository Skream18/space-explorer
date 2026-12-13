#include "objects/Asteroid.h"

#include <cmath>

#include "raymath.h"
#include "rlgl.h"
#include "util/Random.h"

namespace
{
// Indexed by size - 1.
constexpr float kRadius[] = {1.3f, 2.3f, 3.6f};
constexpr float kDamage[] = {10.0f, 20.0f, 34.0f};
constexpr int   kHits[]   = {1, 3, 5};
constexpr int   kScore[]  = {50, 150, 300};
constexpr int   kMaxCracks = 4;
const Color     kCrackColor = {255, 170, 70, 255};  // hot, glowing rock inside

unsigned int g_nextSeed = 1;  // every asteroid gets its own crack pattern
}  // namespace

Asteroid::Asteroid(Size size, const ModelResource* model)
    : m_size(size)
{
    m_radius = kRadius[static_cast<int>(size) - 1];
    m_active = false;
    Repair();
    SetModel(model);  // after m_radius: the model is fitted to it

    // Plan the cracks now, so no work is done while playing. Each crack walks
    // across the surface in small, slightly random steps.
    Random random(g_nextSeed++ * 7919u);
    for (int c = 0; c < kMaxCracks; ++c)
    {
        Vector3 point = Vector3Normalize({random.Range(-1.0f, 1.0f), random.Range(-1.0f, 1.0f), random.Range(-1.0f, 1.0f)});
        Vector3 heading = Vector3Normalize(Vector3CrossProduct(point, {0.3f, 1.0f, 0.2f}));
        std::vector<Vector3> crack{point};
        for (int step = 0; step < 10; ++step)
        {
            heading = Vector3Normalize(Vector3Add(heading, {random.Range(-0.5f, 0.5f), random.Range(-0.5f, 0.5f),
                                                            random.Range(-0.5f, 0.5f)}));
            point = Vector3Normalize(Vector3Add(point, Vector3Scale(heading, 0.24f)));
            crack.push_back(point);
        }
        m_cracks.push_back(crack);
    }
}

int Asteroid::MaxHits() const
{
    return kHits[static_cast<int>(m_size) - 1];
}

float Asteroid::Damage() const
{
    const int maxHits = MaxHits();
    return maxHits > 1 ? static_cast<float>(maxHits - m_hitPoints) / static_cast<float>(maxHits - 1) : 0.0f;
}

HitResult Asteroid::OnShot()
{
    HitResult result;
    if (--m_hitPoints <= 0)
    {
        result.score = kScore[static_cast<int>(m_size) - 1];
        m_active = false;
    }
    return result;
}

HitResult Asteroid::OnCollision()
{
    m_active = false;
    HitResult result;
    result.damage = kDamage[static_cast<int>(m_size) - 1];
    return result;
}

Color Asteroid::Tint() const
{
    return ColorLerp(WHITE, Color{150, 118, 105, 255}, Damage());
}

void Asteroid::Draw() const
{
    Obstacle::Draw();  // first the rock itself, as every obstacle draws it...
    DrawCracks();      // ...then what is special about asteroids
}

void Asteroid::DrawCracks() const
{
    // How many cracks to show: medium rocks open 2 per hit, large ones 1 per hit.
    const int visible = static_cast<int>(std::lround(Damage() * kMaxCracks));
    if (visible == 0) return;

    const Matrix world = WorldMatrix();
    const Vector3 centre = m_position;
    const Vector3 towardsCamera = Vector3Normalize(Vector3Subtract(m_view, centre));
    const float onSurface = m_radius * 1.08f;
    const float thickness = m_radius * 0.07f;

    // Cracks are drawn on top of the rock (depth test off), but only the parts
    // on the side facing the camera, so they never show through the back.
    rlDrawRenderBatchActive();
    rlDisableDepthTest();
    for (int c = 0; c < visible; ++c)
    {
        const std::vector<Vector3>& crack = m_cracks[static_cast<std::size_t>(c)];
        for (std::size_t i = 0; i + 1 < crack.size(); ++i)
        {
            const Vector3 a = Vector3Transform(Vector3Scale(crack[i], onSurface), world);
            const Vector3 b = Vector3Transform(Vector3Scale(crack[i + 1], onSurface), world);
            const Vector3 middle = Vector3Scale(Vector3Add(a, b), 0.5f);
            const Vector3 facing = Vector3Normalize(Vector3Subtract(middle, centre));
            if (Vector3DotProduct(facing, towardsCamera) < 0.2f) continue;
            DrawCylinderEx(a, b, thickness, thickness * 0.7f, 4, kCrackColor);
        }
    }
    rlDrawRenderBatchActive();
    rlEnableDepthTest();
}

void Asteroid::DrawShape() const
{
    DrawSphereEx({0.0f, 0.0f, 0.0f}, m_radius, 6, 8, Color{150, 135, 120, 255});
}

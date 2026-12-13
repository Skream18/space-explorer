#include "objects/Asteroid.h"

namespace
{
// Indexed by size - 1.
constexpr float kRadius[] = {1.3f, 2.3f, 3.6f};
constexpr float kDamage[] = {10.0f, 20.0f, 34.0f};
constexpr int   kScore[]  = {50, 100, 200};
}

Asteroid::Asteroid(Size size, const ModelResource* model)
    : m_size(size)
{
    m_radius = kRadius[static_cast<int>(size) - 1];
    m_active = false;
    Repair();
    SetModel(model);  // after m_radius: the model is fitted to it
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

void Asteroid::DrawShape() const
{
    DrawSphereEx({0.0f, 0.0f, 0.0f}, m_radius, 6, 8, Color{120, 110, 100, 255});
}

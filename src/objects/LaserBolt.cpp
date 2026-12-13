#include "objects/LaserBolt.h"

namespace
{
constexpr float kSpeed = 380.0f;
constexpr float kRange = -340.0f;
constexpr float kLength = 4.0f;
}

LaserBolt::LaserBolt()
{
    m_radius = 0.4f;
    m_active = false;  // sleeps in the pool until fired
}

void LaserBolt::Fire(Vector3 from)
{
    m_position = from;
    m_previous = from;
    m_active = true;
}

void LaserBolt::Update(float deltaSeconds)
{
    m_previous = m_position;
    m_position.z -= kSpeed * deltaSeconds;
    if (m_position.z < kRange) m_active = false;
}

void LaserBolt::Draw() const
{
    const Vector3 tail = {m_position.x, m_position.y, m_position.z + kLength};
    DrawCylinderEx(tail, m_position, 0.09f, 0.09f, 6, Color{190, 225, 255, 255});
}

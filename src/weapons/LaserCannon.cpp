#include "weapons/LaserCannon.h"

#include <algorithm>
#include <memory>

namespace
{
constexpr int   kPoolSize = 64;
constexpr float kSecondsBetweenShots = 0.13f;
constexpr float kHeatPerShot = 0.065f;
constexpr float kCoolingPerSecond = 0.32f;
constexpr float kRestartHeat = 0.35f;  // an overheated cannon restarts below this
constexpr float kWingOffset = 1.1f;
}

LaserCannon::LaserCannon()
{
    for (int i = 0; i < kPoolSize; ++i) m_bolts.Add(std::make_unique<LaserBolt>());
}

void LaserCannon::Update(float deltaSeconds, bool trigger, Vector3 shuttlePosition)
{
    m_fired = false;
    m_cooldown = std::max(0.0f, m_cooldown - deltaSeconds);
    m_heat = std::max(0.0f, m_heat - kCoolingPerSecond * deltaSeconds);
    if (m_overheated && m_heat < kRestartHeat) m_overheated = false;

    m_bolts.ForEachActive([&](LaserBolt& bolt) { bolt.Update(deltaSeconds); });

    if (!trigger || m_overheated || m_cooldown > 0.0f) return;

    if (LaserBolt* bolt = m_bolts.Acquire())
    {
        const float side = m_leftNext ? -kWingOffset : kWingOffset;
        m_leftNext = !m_leftNext;
        bolt->Fire({shuttlePosition.x + side, shuttlePosition.y, shuttlePosition.z - 2.0f});
        m_cooldown = kSecondsBetweenShots;
        m_fired = true;
        m_heat = std::min(1.0f, m_heat + kHeatPerShot);
        if (m_heat >= 1.0f) m_overheated = true;
    }
}

void LaserCannon::Draw() const
{
    m_bolts.ForEachActive([](const LaserBolt& bolt) { bolt.Draw(); });
}

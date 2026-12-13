#include "world/ObstacleField.h"

#include <algorithm>
#include <cmath>

#include "core/AssetManager.h"
#include "objects/Asteroid.h"
#include "objects/Astronaut.h"
#include "objects/CubeSat.h"
#include "objects/Satellite.h"
#include "objects/Shuttle.h"
#include "world/RockMeshFactory.h"
#include "raymath.h"

namespace
{
constexpr float kSpawnZ = -320.0f;
constexpr float kStartInterval = 0.42f;  // seconds between spawns at level 0
constexpr float kMinInterval = 0.14f;
constexpr float kLevelFactor = 1.1f;     // each level: 10% more often
const Color kRockColor = {205, 188, 165, 255};  // light, warm rock: stands out against space
}

ObstacleField::ObstacleField(AssetManager& assets)
{
    const ModelResource* bennu = assets.GetModel("assets/models/asteroid.glb");
    for (unsigned int seed = 1; seed <= 4; ++seed)
    {
        auto rock = std::make_unique<ModelResource>(RockMeshFactory::Build(seed * 77));
        assets.ApplyLighting(*rock);
        Model view = rock->Get();
        view.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = kRockColor;
        m_rocks.push_back(std::move(rock));
    }

    if (bennu != nullptr)
    {
        // 'Model' holds pointers, so changing a copy's material changes the real one.
        Model view = bennu->Get();
        for (int m = 0; m < view.materialCount; ++m) view.materials[m].maps[MATERIAL_MAP_DIFFUSE].color = kRockColor;
    }

    // 90 asteroids: mixed sizes, some using NASA's Bennu model.
    for (int i = 0; i < 90; ++i)
    {
        const auto size = static_cast<Asteroid::Size>(1 + i % 3);
        const ModelResource* model = (i % 5 == 0 && bennu != nullptr)
                                         ? bennu
                                         : m_rocks[static_cast<size_t>(i) % m_rocks.size()].get();
        m_pool.Add(std::make_unique<Asteroid>(size, model));
    }

    // 11 protected objects: roughly one spawn in four.
    for (int i = 0; i < 2; ++i)
    {
        m_pool.Add(std::make_unique<Satellite>(assets.GetModel("assets/models/hubble.glb")));
        m_pool.Add(std::make_unique<Satellite>(assets.GetModel("assets/models/tdrs.glb")));
        m_pool.Add(std::make_unique<CubeSat>(assets.GetModel("assets/models/cubesat1.glb")));
        m_pool.Add(std::make_unique<CubeSat>(assets.GetModel("assets/models/cubesat2.glb")));
    }
    for (int i = 0; i < 3; ++i)
    {
        m_pool.Add(std::make_unique<Astronaut>(assets.GetModel("assets/models/astronaut.glb")));
    }
}

void ObstacleField::Update(float deltaSeconds, float forwardSpeed, Vector3 shuttlePosition)
{
    m_spawnTimer -= deltaSeconds;
    if (m_spawning && m_spawnTimer <= 0.0f)
    {
        // Often a group arrives together: one more rock in three at the
        // start, more as the levels go up.
        Spawn(shuttlePosition);
        const float groupChance = std::min(0.8f, 0.35f + 0.08f * static_cast<float>(m_level));
        if (m_random.Chance(groupChance)) Spawn(shuttlePosition);
        if (m_random.Chance(groupChance * 0.5f)) Spawn(shuttlePosition);
        const float faster = std::pow(kLevelFactor, static_cast<float>(m_level));
        m_spawnTimer = std::max(kMinInterval, kStartInterval / faster);
    }

    m_pool.ForEachActive([&](Obstacle& obstacle) {
        obstacle.SetWorldSpeed(forwardSpeed * 0.6f);
        obstacle.Update(deltaSeconds);
    });
}

void ObstacleField::Spawn(Vector3 shuttlePosition)
{
    const auto start = static_cast<size_t>(m_random.Range(0, static_cast<int>(m_pool.Size()) - 1));
    Obstacle* obstacle = m_pool.Acquire(start);
    if (obstacle == nullptr) return;  // all busy

    // Half the obstacles come anywhere in (and a little beyond) the play area;
    // the other half come near the shuttle, wherever it is - so hiding at the
    // edges of the screen is never safe.
    const float w = Shuttle::kAreaHalfWidth;
    const float h = Shuttle::kAreaHalfHeight;
    Vector3 position = {m_random.Range(-w * 1.1f, w * 1.1f), m_random.Range(-h * 1.1f, h * 1.1f), kSpawnZ};
    if (m_random.Chance(0.5f))
    {
        position.x = Clamp(shuttlePosition.x + m_random.Range(-9.0f, 9.0f), -w, w);
        position.y = Clamp(shuttlePosition.y + m_random.Range(-6.0f, 6.0f), -h, h);
    }

    // dynamic_cast asks "is this Obstacle really an Asteroid?"
    if (auto* asteroid = dynamic_cast<Asteroid*>(obstacle)) asteroid->Repair();

    const float extra = 4.0f * static_cast<float>(m_level);  // later levels: rocks rush in faster
    const Vector3 axis = {m_random.Range(-1.0f, 1.0f), m_random.Range(-1.0f, 1.0f), 0.5f};
    obstacle->Spawn(position, m_random.Range(0.0f, 15.0f) + extra, axis,
                    m_random.Range(15.0f, 70.0f));
}

void ObstacleField::SetViewPosition(Vector3 view)
{
    m_pool.ForEachActive([view](Obstacle& obstacle) { obstacle.SetViewPosition(view); });
}

void ObstacleField::Draw() const
{
    m_pool.ForEachActive([](const Obstacle& obstacle) { obstacle.Draw(); });
}

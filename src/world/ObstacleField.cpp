#include "world/ObstacleField.h"

#include <algorithm>

#include "core/AssetManager.h"
#include "objects/Asteroid.h"
#include "objects/Astronaut.h"
#include "objects/CubeSat.h"
#include "objects/Satellite.h"
#include "objects/Shuttle.h"
#include "world/RockMeshFactory.h"

namespace
{
constexpr float kSpawnZ = -320.0f;
constexpr float kStartInterval = 0.85f;  // seconds between spawns at the start
constexpr float kEndInterval = 0.28f;    // ...and at full difficulty
constexpr float kRampSeconds = 150.0f;
}

ObstacleField::ObstacleField(AssetManager& assets)
{
    const ModelResource* bennu = assets.GetModel("assets/models/asteroid.glb");
    for (unsigned int seed = 1; seed <= 4; ++seed)
    {
        auto rock = std::make_unique<ModelResource>(RockMeshFactory::Build(seed * 77));
        assets.ApplyLighting(*rock);
        Model view = rock->Get();
        view.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = {150, 134, 118, 255};
        m_rocks.push_back(std::move(rock));
    }

    // 36 asteroids: mixed sizes, some using NASA's Bennu model.
    for (int i = 0; i < 36; ++i)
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
    m_elapsed += deltaSeconds;
    m_spawnTimer -= deltaSeconds;
    if (m_spawnTimer <= 0.0f)
    {
        Spawn(shuttlePosition);
        const float ramp = std::min(1.0f, m_elapsed / kRampSeconds);
        m_spawnTimer = kStartInterval + (kEndInterval - kStartInterval) * ramp;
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

    Vector3 position = {m_random.Range(-Shuttle::kAreaHalfWidth, Shuttle::kAreaHalfWidth),
                        m_random.Range(-Shuttle::kAreaHalfHeight, Shuttle::kAreaHalfHeight), kSpawnZ};
    // Sometimes aim straight at the pilot, so sitting still is not safe.
    if (m_random.Chance(0.3f))
    {
        position.x = shuttlePosition.x;
        position.y = shuttlePosition.y;
    }

    // dynamic_cast asks "is this Obstacle really an Asteroid?"
    if (auto* asteroid = dynamic_cast<Asteroid*>(obstacle)) asteroid->Repair();

    const float difficulty = std::min(1.0f, m_elapsed / kRampSeconds);
    const Vector3 axis = {m_random.Range(-1.0f, 1.0f), m_random.Range(-1.0f, 1.0f), 0.5f};
    obstacle->Spawn(position, m_random.Range(0.0f, 15.0f) + 30.0f * difficulty, axis,
                    m_random.Range(15.0f, 70.0f));
}

void ObstacleField::Draw() const
{
    m_pool.ForEachActive([](const Obstacle& obstacle) { obstacle.Draw(); });
}

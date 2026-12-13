#pragma once
// =============================================================================
//  ObstacleField - spawns and manages everything drifting towards the shuttle.
//
//  All obstacles are created once, in an ObjectPool<Obstacle> that holds rocks
//  and protected objects side by side. Each level spawns them more often and
//  sends them in faster.
// =============================================================================

#include <memory>
#include <vector>

#include "core/ModelResource.h"
#include "objects/Obstacle.h"
#include "util/ObjectPool.h"
#include "util/Random.h"

class AssetManager;

class ObstacleField
{
public:
    explicit ObstacleField(AssetManager& assets);

    void Update(float deltaSeconds, float forwardSpeed, Vector3 shuttlePosition);

    void SetLevel(int level) { m_level = level; }
    void SetSpawning(bool spawning) { m_spawning = spawning; }  // off during the rules intro
    void SetViewPosition(Vector3 view);
    void Draw() const;

    ObjectPool<Obstacle>& Obstacles() { return m_pool; }
    const ObjectPool<Obstacle>& Obstacles() const { return m_pool; }

private:
    void Spawn(Vector3 shuttlePosition);

    // Declared before the pool: the pool's asteroids point at these rocks.
    std::vector<std::unique_ptr<ModelResource>> m_rocks;
    ObjectPool<Obstacle> m_pool;
    Random m_random;
    float m_spawnTimer = 1.5f;  // a short calm start
    int   m_level = 0;
    bool  m_spawning = true;
};

#pragma once
// LaunchTower - the steel service tower beside the launch pad, built from
// simple boxes in code (there is no NASA model of it).

#include "objects/GameObject.h"

class LaunchTower : public GameObject
{
public:
    explicit LaunchTower(Vector3 position) { m_position = position; }

    void Update(float /*deltaSeconds*/) override {}  // it does not move
    void Draw() const override;

    static constexpr float kHeight = 26.0f;
};

#pragma once
// LaserBolt - one shot from the laser cannon. It flies straight ahead (-Z).

#include "objects/GameObject.h"

class LaserBolt : public GameObject
{
public:
    LaserBolt();

    void Fire(Vector3 from);
    void Update(float deltaSeconds) override;
    void Draw() const override;

    // Where it was last frame: used so fast bolts cannot skip past a target.
    Vector3 PreviousPosition() const { return m_previous; }

private:
    Vector3 m_previous{};
};

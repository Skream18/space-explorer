#pragma once
// =============================================================================
//  LaserCannon - fires bolts from alternating wings.
//
//  Ammunition is unlimited, but each shot adds heat. If the cannon overheats it
//  locks until it has cooled down, so holding the trigger has a cost.
// =============================================================================

#include "objects/LaserBolt.h"
#include "util/ObjectPool.h"

class LaserCannon
{
public:
    LaserCannon();

    void Update(float deltaSeconds, bool trigger, Vector3 shuttlePosition);
    void Draw() const;

    float Heat() const { return m_heat; }  // 0 = cold, 1 = overheated
    bool  IsOverheated() const { return m_overheated; }
    bool  FiredThisFrame() const { return m_fired; }  // for the shot sound
    ObjectPool<LaserBolt>& Bolts() { return m_bolts; }

private:
    ObjectPool<LaserBolt> m_bolts;
    float m_heat = 0.0f;
    float m_cooldown = 0.0f;  // time until the next shot is allowed
    bool  m_overheated = false;
    bool  m_leftNext = true;
    bool  m_fired = false;
};

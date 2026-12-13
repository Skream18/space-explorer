#pragma once
// =============================================================================
//  ProtectedObject - things the player must NOT harm.
//
//  It sits in the middle of the family tree:
//      GameObject -> Obstacle -> ProtectedObject -> Satellite/CubeSat/Astronaut
//  The penalty rules are written once here and inherited by all three.
// =============================================================================

#include "objects/Obstacle.h"

class ProtectedObject : public Obstacle
{
public:
    bool IsProtected() const override { return true; }
    HitResult OnShot() override;
    HitResult OnCollision() override;
    Color DebrisColor() const override { return {200, 210, 225, 255}; }

    // Shown in the warning message.
    virtual const char* Label() const = 0;

    // Shooting one takes away this share of the score (10%).
    static constexpr float kShotPenalty = 0.10f;

protected:
    ProtectedObject(float radius, const ModelResource* model);
};

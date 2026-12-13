#pragma once
// Astronaut - a protected object that is RESCUED by flying through it.
// It overrides OnCollision(): the same call that hurts you for a satellite
// gives you bonus points here (polymorphism).

#include "objects/ProtectedObject.h"

class Astronaut : public ProtectedObject
{
public:
    explicit Astronaut(const ModelResource* model) : ProtectedObject(1.2f, model) {}
    const char* Label() const override { return "ASTRONAUT"; }
    bool IsPickup() const override { return true; }
    HitResult OnCollision() override;

    static constexpr int kRescueBonus = 300;

protected:
    void DrawShape() const override;
};

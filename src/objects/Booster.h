#pragma once
// Booster - one of the two white solid rocket boosters on the tank's sides.

#include "objects/StackPart.h"

class Booster : public StackPart
{
public:
    // 'side' is -1 for the left booster and +1 for the right one.
    Booster(const ModelResource* model, float side);

    // Where its flame comes out, in the world.
    Vector3 Nozzle() const { return PointInWorld({0.0f, 0.0f, kLength * 0.5f + 0.3f}); }

    static constexpr float kLength = 9.5f;
    static constexpr float kRadius = 0.61f;

protected:
    void DrawShape() const override;
};

#include "objects/Booster.h"

Booster::Booster(const ModelResource* model, float side)
    : StackPart(model, kLength, kRadius, {side * 1.66f, -1.85f, -0.4f})
{
}

void Booster::DrawShape() const
{
    const Color white = {232, 232, 226, 255};
    const float back = kLength * 0.5f;
    const float noseStart = -back + kRadius * 2.5f;
    DrawCylinderEx({0.0f, 0.0f, back}, {0.0f, 0.0f, noseStart}, kRadius, kRadius, 18, white);
    DrawCylinderEx({0.0f, 0.0f, noseStart}, {0.0f, 0.0f, -back}, kRadius, 0.05f, 18, white);
    DrawCylinderEx({0.0f, 0.0f, back}, {0.0f, 0.0f, back + 0.4f}, kRadius * 0.6f, kRadius * 0.85f, 18,
                   Color{70, 70, 74, 255});  // nozzle
}

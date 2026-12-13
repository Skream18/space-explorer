#include "objects/ExternalTank.h"

// The shuttle's belly faces -Y in its own space, so the tank sits below it.
ExternalTank::ExternalTank(const ModelResource* model)
    : StackPart(model, kLength, kRadius, {0.0f, -1.85f, -1.0f})
{
}

void ExternalTank::DrawShape() const
{
    const Color foam = {196, 104, 46, 255};  // the tank's orange insulation foam
    const float back = kLength * 0.5f;
    const float noseStart = -back + kRadius * 2.2f;
    DrawCylinderEx({0.0f, 0.0f, back}, {0.0f, 0.0f, noseStart}, kRadius, kRadius, 24, foam);
    DrawCylinderEx({0.0f, 0.0f, noseStart}, {0.0f, 0.0f, -back}, kRadius, 0.08f, 24, foam);
}

#include "objects/Satellite.h"

void Satellite::DrawShape() const
{
    DrawCube({0.0f, 0.0f, 0.0f}, 1.4f, 1.4f, 1.8f, Color{205, 170, 90, 255});   // body
    DrawCube({-2.0f, 0.0f, 0.0f}, 2.2f, 0.1f, 1.2f, Color{40, 70, 140, 255});  // solar panels
    DrawCube({2.0f, 0.0f, 0.0f}, 2.2f, 0.1f, 1.2f, Color{40, 70, 140, 255});
}

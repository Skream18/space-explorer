#include "objects/CubeSat.h"

void CubeSat::DrawShape() const
{
    DrawCube({0.0f, 0.0f, 0.0f}, 1.4f, 1.4f, 1.4f, Color{60, 70, 90, 255});
    DrawCubeWires({0.0f, 0.0f, 0.0f}, 1.45f, 1.45f, 1.45f, Color{210, 215, 225, 255});
}

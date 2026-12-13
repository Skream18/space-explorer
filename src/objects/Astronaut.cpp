#include "objects/Astronaut.h"

HitResult Astronaut::OnCollision()
{
    m_active = false;  // picked up
    HitResult result;
    result.score = kRescueBonus;
    result.rescues = 1;
    return result;
}

void Astronaut::DrawShape() const
{
    const Color suit = {232, 232, 228, 255};
    DrawCube({0.0f, 0.0f, 0.0f}, 0.8f, 1.1f, 0.5f, suit);               // body
    DrawSphere({0.0f, 0.95f, 0.0f}, 0.4f, suit);                        // helmet
    DrawSphere({0.0f, 0.95f, 0.25f}, 0.25f, Color{40, 50, 70, 255});    // visor
    DrawCube({-0.25f, -0.95f, 0.0f}, 0.3f, 0.8f, 0.3f, suit);           // legs
    DrawCube({0.25f, -0.95f, 0.0f}, 0.3f, 0.8f, 0.3f, suit);
    DrawCube({-0.65f, 0.1f, 0.0f}, 0.4f, 0.25f, 0.25f, suit);           // arms
    DrawCube({0.65f, 0.1f, 0.0f}, 0.4f, 0.25f, 0.25f, suit);
}

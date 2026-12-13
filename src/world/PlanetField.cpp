#include "world/PlanetField.h"

#include <algorithm>

namespace
{
constexpr float kPassedZ = -260.0f;  // by now it has slid off the side of the view
constexpr float kSpacing = 520.0f;
}

PlanetField::PlanetField(const PlanetLibrary& library)
{
    struct Spec { PlanetKind kind; float radius; };
    const Spec specs[] = {{PlanetKind::Earth, 190.0f}, {PlanetKind::Moon, 55.0f}, {PlanetKind::Mars, 100.0f},
                          {PlanetKind::Saturn, 130.0f}, {PlanetKind::Jupiter, 240.0f}};
    float z = -650.0f;
    for (const Spec& spec : specs)
    {
        m_planets.push_back(std::make_unique<Planet>(library, spec.kind, spec.radius));
        Place(*m_planets.back(), z);
        z -= kSpacing;
    }
    // Start with a large Earth on the right, like a postcard from orbit.
    m_planets.front()->SetPosition({360.0f, -130.0f, -650.0f});
}

void PlanetField::Place(Planet& planet, float z)
{
    m_side = -m_side;
    // The farther away, the farther off-centre, so distant planets do not pile
    // up in the middle of the screen. Left ones sit high, right ones low.
    const float distance = -z;
    const float x = m_side * (planet.Radius() + distance * m_random.Range(0.30f, 0.45f));
    const float y = -m_side * distance * m_random.Range(0.04f, 0.20f);
    planet.SetPosition({x, y, z});
}

void PlanetField::Update(float deltaSeconds, float forwardSpeed)
{
    float farthest = 0.0f;
    for (const auto& planet : m_planets) farthest = std::min(farthest, planet->Position().z);

    for (const auto& planet : m_planets)
    {
        planet->Update(deltaSeconds);
        planet->Approach(forwardSpeed * 0.12f * deltaSeconds);
        if (planet->Position().z > kPassedZ) Place(*planet, farthest - kSpacing);
    }
}

void PlanetField::Draw(const Camera3D& camera)
{
    // Farthest first, so see-through halos and rings blend correctly.
    std::sort(m_planets.begin(), m_planets.end(),
              [](const auto& a, const auto& b) { return a->Position().z < b->Position().z; });
    for (const auto& planet : m_planets)
    {
        planet->SetViewPosition(camera.position);
        planet->Draw();
    }
}

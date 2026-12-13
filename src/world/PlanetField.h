#pragma once
// =============================================================================
//  PlanetField - a queue of planets ahead of the shuttle. They grow as they get
//  closer; once one has passed by, it goes to the back of the queue.
// =============================================================================

#include <memory>
#include <vector>

#include "objects/Planet.h"
#include "util/Random.h"

class PlanetField
{
public:
    explicit PlanetField(const PlanetLibrary& library);

    void Update(float deltaSeconds, float forwardSpeed);
    void Draw(const Camera3D& camera);

private:
    void Place(Planet& planet, float z);

    std::vector<std::unique_ptr<Planet>> m_planets;
    Random m_random;
    float m_side = -1.0f;  // planets alternate left and right
};

#pragma once
// =============================================================================
//  Planet - a huge, distant, decorative world. It never collides with anything.
//  It is a GameObject like the shuttle and the asteroids, so it has the same
//  Update() and Draw() functions, implemented in its own way.
// =============================================================================

#include "objects/GameObject.h"
#include "world/PlanetLibrary.h"

class Planet : public GameObject
{
public:
    Planet(const PlanetLibrary& library, PlanetKind kind, float radius);

    void Update(float deltaSeconds) override;  // spins
    void Draw() const override;

    // Moves it closer to the shuttle (the field controls how fast).
    void Approach(float distance) { m_position.z += distance; }
    // The camera position is needed to draw the atmosphere correctly.
    void SetViewPosition(Vector3 view) { m_view = view; }
    // The halo only looks right from outside the atmosphere.
    void SetShowHalo(bool show) { m_showHalo = show; }
    void SetShowClouds(bool show) { m_showClouds = show; }

private:
    Matrix Transform(float scale, float spinDegrees) const;

    const PlanetLibrary& m_library;
    PlanetKind m_kind;
    float m_spin = 0.0f;
    float m_cloudSpin = 0.0f;
    Vector3 m_view{};
    bool m_showHalo = true;
    bool m_showClouds = true;
};

#pragma once
// =============================================================================
//  Sun - so far away that it keeps the same place in the sky: a bright ball
//  with soft glow "billboards" (flat pictures that always face the camera).
// =============================================================================

#include "objects/GameObject.h"
#include "world/PlanetLibrary.h"

class Sun : public GameObject
{
public:
    explicit Sun(const PlanetLibrary& library) : m_library(library) {}

    void SetCamera(const Camera3D& camera);
    void Update(float deltaSeconds) override;
    void Draw() const override;

private:
    const PlanetLibrary& m_library;
    Camera3D m_camera{};
    float m_spin = 0.0f;
};

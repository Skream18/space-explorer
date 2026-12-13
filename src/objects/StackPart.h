#pragma once
// =============================================================================
//  StackPart - a piece bolted to the shuttle at launch: the external fuel tank
//  or a solid rocket booster.
//
//  While ATTACHED it simply rides along with the shuttle. When DETACHED it
//  becomes its own object with a velocity and a tumble, and falls away.
//
//  It is abstract: Booster and ExternalTank inherit everything here and only
//  add their size, position and fallback shape.
// =============================================================================

#include "objects/GameObject.h"
#include "raymath.h"

class ModelResource;

class StackPart : public GameObject
{
public:
    void Update(float deltaSeconds) override;  // only moves once detached
    void Draw() const override;

    bool IsAttached() const { return m_attached; }

    // Rides along: 'stack' is the shuttle's WorldTransform().
    void Follow(const Matrix& stack);

    // Lets go with a starting velocity and a tumble (degrees per second).
    void Detach(Vector3 velocity, Vector3 spinAxis, float spinDegreesPerSecond);

    // A point given in the part's own space (long axis = Z), in the world.
    Vector3 PointInWorld(Vector3 local) const { return Vector3Transform(local, m_world); }
    float Length() const { return m_length; }

protected:
    // 'offset' = where the part's centre sits in the shuttle's own space.
    StackPart(const ModelResource* model, float length, float radius, Vector3 offset);

    // Fallback look, in the part's own space: nose towards -Z, centred.
    virtual void DrawShape() const = 0;

private:
    const ModelResource* m_model;  // non-owning; may be nullptr
    Matrix  m_fit{};
    Vector3 m_offset;
    float   m_length;
    Matrix  m_world = MatrixIdentity();  // the part's own space -> world
    Vector3 m_velocity{};
    Vector3 m_spinAxis{1.0f, 0.0f, 0.0f};
    float   m_spinSpeed = 0.0f;
    bool    m_attached = true;
};

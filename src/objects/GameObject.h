#pragma once
// =============================================================================
//  GameObject - the abstract base class for everything that exists in the 3D
//  world: the shuttle now; asteroids, satellites, planets and more later.
//
//  It holds what all of them share (a position, a size for collisions, whether
//  it is active) and declares what all of them must be able to do (Update and
//  Draw). Each derived class decides HOW it moves and looks.
//
//  OOP ideas: abstraction, inheritance, polymorphism, encapsulation.
// =============================================================================

#include "raylib.h"

class GameObject
{
public:
    GameObject() = default;
    virtual ~GameObject() = default;  // virtual: see GameState.h for why

    // Pure virtual: every kind of object must write its own version.
    virtual void Update(float deltaSeconds) = 0;
    virtual void Draw() const = 0;

    // --- Getters: other code may READ these values... ---
    Vector3 Position() const { return m_position; }
    float   Radius() const { return m_radius; }
    bool    IsActive() const { return m_active; }

    // --- ...and change them only through these functions. ---
    void SetPosition(Vector3 position) { m_position = position; }
    void SetActive(bool active) { m_active = active; }

    // True when the two objects' collision spheres overlap.
    bool Overlaps(const GameObject& other) const;

protected:
    // 'protected': derived classes (Shuttle, Asteroid...) may use these directly.
    Vector3 m_position{0.0f, 0.0f, 0.0f};
    float   m_radius = 1.0f;   // collision sphere radius, in world units
    bool    m_active = true;   // inactive objects are skipped (used by pooling later)
};

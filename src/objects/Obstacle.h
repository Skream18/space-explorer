#pragma once
// =============================================================================
//  Obstacle - abstract base for everything drifting towards the shuttle.
//
//  Asteroids should be shot; satellites, CubeSats and astronauts must not be.
//  The game does not need to ask "what kind are you?": it calls OnShot() or
//  OnCollision() through an Obstacle reference and each class answers for
//  itself. That is polymorphism.
// =============================================================================

#include "objects/GameObject.h"
#include "objects/HitResult.h"
#include "raylib.h"

class ModelResource;

class Obstacle : public GameObject
{
public:
    // Wakes the obstacle up at a new place with its own drift and tumble.
    void Spawn(Vector3 position, float ownSpeed, Vector3 spinAxis, float spinDegreesPerSecond);

    void Update(float deltaSeconds) override;
    void Draw() const override;

    // The world moves towards the shuttle; the field sets this every frame.
    void SetWorldSpeed(float speed) { m_worldSpeed = speed; }

    Vector3 PreviousPosition() const { return m_previous; }

    // The camera position, so details can be drawn on the side facing us.
    void SetViewPosition(Vector3 view) { m_view = view; }

    // Returns true the first time it is asked after passing the shuttle.
    bool ConsumePassed(float shuttleZ);

    virtual bool IsProtected() const = 0;
    virtual HitResult OnShot() = 0;       // hit by a laser
    virtual HitResult OnCollision() = 0;  // flown into
    virtual Color DebrisColor() const = 0;

    // Pickups are collected by flying through them (astronauts).
    virtual bool IsPickup() const { return false; }

protected:
    // Uses a 3D model, resized to fit the collision sphere. nullptr is allowed.
    void SetModel(const ModelResource* model);

    // Fallback look, drawn around (0,0,0) when there is no model.
    virtual void DrawShape() const = 0;

    // Colour multiplied over the model (asteroids darken as they are damaged).
    virtual Color Tint() const { return WHITE; }

    // The obstacle's own space -> world (its tumble and position).
    Matrix WorldMatrix() const;

    Vector3 m_view{};

private:
    const ModelResource* m_model = nullptr;  // non-owning
    Matrix  m_fit{};                         // centres and resizes the model
    Vector3 m_previous{};
    Vector3 m_spinAxis{0.0f, 1.0f, 0.0f};
    float   m_spinSpeed = 0.0f;
    float   m_angle = 0.0f;
    float   m_ownSpeed = 0.0f;
    float   m_worldSpeed = 0.0f;
    bool    m_passed = false;
};

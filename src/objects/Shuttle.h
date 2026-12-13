#pragma once
// =============================================================================
//  Shuttle - the player's space shuttle.
//
//  What it does:
//   * Steering with inertia: the controls set a TARGET velocity and the real
//     velocity eases towards it, so the shuttle feels heavy instead of snapping.
//   * Stays inside a fixed play area (it cannot fly off the screen).
//   * Banks (rolls) into turns and tilts its nose up/down when climbing/diving.
//   * Boost: faster, bigger flames, uses a meter that refills over time.
//   * Hull health (used for collisions in milestone 3).
//   * Looks: the NASA model if assets/models/shuttle.glb exists, otherwise a
//     shuttle built from simple shapes in code.
//
//  The shuttle never moves forward itself. It stays near z = 0 and the WORLD
//  moves towards it at ForwardSpeed(); that keeps the numbers small and simple.
//
//  The shuttle does not read the keyboard. FlightState reads the keys and passes
//  a ShuttleControls value in. Keeping input separate from the shuttle's logic
//  means the shuttle could also be flown by a script (we use that in the launch
//  cinematic later).
// =============================================================================

#include "fx/ParticleEmitter.h"
#include "fx/ParticleSystem.h"
#include "objects/GameObject.h"
#include "weapons/LaserCannon.h"
#include "raylib.h"
#include "raymath.h"

class ModelResource;

// What the pilot is asking for this frame. Each axis goes from -1 to +1.
struct ShuttleControls
{
    float horizontal = 0.0f;  // -1 = left,  +1 = right
    float vertical   = 0.0f;  // -1 = down,  +1 = up
    bool  boost      = false;
    bool  fire       = false;
};

class Shuttle : public GameObject
{
public:
    // 'model' may be nullptr: then the procedural fallback shuttle is drawn.
    // 'softDot' is the texture for the engine exhaust particles.
    Shuttle(const ModelResource* model, const Texture2D& softDot);

    void SetControls(const ShuttleControls& controls) { m_controls = controls; }

    void Update(float deltaSeconds) override;
    void Draw() const override;

    // --- Read-only information for the camera, HUD and world ---
    float ForwardSpeed() const { return m_forwardSpeed; }  // units per second
    float BoostFraction() const { return m_boost; }         // 0 = empty, 1 = full
    bool  IsBoosting() const { return m_boosting; }
    bool  IsBoostLocked() const { return m_boostLocked; }  // empty: must refill first
    float Health() const { return m_health; }               // 0..kMaxHealth
    bool  IsDestroyed() const { return m_health <= 0.0f; }

    void TakeDamage(float amount);

    // 1 = normal; 1.1 = 10% faster (each new level).
    void SetSpeedScale(float scale) { m_speedScale = scale; }

    // --- Used by the launch cinematic, which flies the shuttle from a script ---
    // Scripted: Update() only animates the engines; position and turn are set
    // from outside, and the play-area limits do not apply.
    void SetScripted(bool scripted) { m_scripted = scripted; }
    void SetOrientation(const Matrix& orientation) { m_orientation = orientation; }
    void SetEnginesOn(bool on) { m_enginesOn = on; }

    // Turn and position together: the shuttle's own space -> the world.
    // Parts attached to the shuttle (tank, boosters) use it too.
    Matrix WorldTransform() const;

    // Brief protection after a hit, so one rock cannot hit twice.
    bool IsInvulnerable() const { return m_invulnerable > 0.0f; }

    LaserCannon&       Cannon() { return m_cannon; }
    const LaserCannon& Cannon() const { return m_cannon; }

    // The play area: the shuttle's centre stays within +/- these values.
    // Wide and short, like the screen, so the shuttle can reach every part of it.
    static constexpr float kAreaHalfWidth  = 22.0f;
    static constexpr float kAreaHalfHeight = 12.0f;
    static constexpr float kMaxHealth = 100.0f;
    static constexpr float kLength = 8.0f;  // nose to tail, in world units

private:
    void UpdateSteering(float deltaSeconds);
    void UpdateBoost(float deltaSeconds);
    void UpdateExhaust(float deltaSeconds);

    void DrawModel() const;
    void DrawProceduralShuttle() const;
    void DrawEngines() const;  // engine bells and flames

    ParticleSystem  m_exhaust;       // in the shuttle's own space
    ParticleEmitter m_engines[3];

    const ModelResource* m_model = nullptr;  // non-owning: AssetManager owns it
    Matrix m_modelFix{};  // turns and scales the NASA model to face -Z, kLength long

    ShuttleControls m_controls;
    LaserCannon     m_cannon;   // composition: the shuttle HAS a cannon
    float           m_invulnerable = 0.0f;  // seconds left

    Vector3 m_velocity{0.0f, 0.0f, 0.0f};  // sideways / up-down speed
    float m_forwardSpeed = 0.0f;
    float m_rollDegrees  = 0.0f;
    float m_pitchDegrees = 0.0f;
    float m_boost        = 1.0f;
    bool  m_boosting     = false;
    bool  m_boostLocked  = false;
    float m_health       = kMaxHealth;
    Matrix m_orientation = MatrixIdentity();  // extra turn, e.g. pointing up on the pad
    bool  m_scripted     = false;
    bool  m_enginesOn    = true;
    float m_speedScale   = 1.0f;
};

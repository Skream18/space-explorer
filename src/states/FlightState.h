#pragma once
// =============================================================================
//  FlightState - the main gameplay screen.
//
//  It is built from smaller objects (composition). Each frame it:
//    1. reads the keyboard and passes the controls to the shuttle,
//    2. updates every object,
//    3. checks what hit what, and applies the results,
//    4. draws the 3D scene, then the HUD on top.
// =============================================================================

#include "camera/ChaseCamera.h"
#include "core/GameState.h"
#include "fx/ParticleEmitter.h"
#include "fx/ParticleSystem.h"
#include "objects/HitResult.h"
#include "objects/Shuttle.h"
#include "systems/ScoreManager.h"
#include "objects/Sun.h"
#include "ui/HUD.h"
#include "world/ObstacleField.h"
#include "world/PlanetField.h"
#include "world/SpaceDust.h"
#include "world/StarField.h"
#include "util/Random.h"

class Obstacle;

class FlightState : public GameState
{
public:
    // 'showRules': show the three rules first (after the launch, not on restart).
    explicit FlightState(GameContext& context, bool showRules = false);

    void Update(float deltaSeconds) override;
    void Draw() const override;
    const char* Name() const override { return "FlightState"; }

private:
    ShuttleControls ReadControls() const;
    void CheckLaserHits();
    void CheckShuttleHits();
    void Apply(const HitResult& result, const Obstacle& obstacle);
    void CheckGameOver(float deltaSeconds);
    void UpdatePauseMenu();
    void UpdateLevel();
    void DrawRules() const;
    void DrawPauseMenu() const;

    // Members are built in this order. The camera follows the shuttle, so the
    // shuttle MUST be declared first.
    Shuttle        m_shuttle;
    ChaseCamera    m_camera;
    StarField      m_stars;
    SpaceDust      m_dust;
    // mutable: Draw() is const, but drawing re-sorts the planets by distance.
    mutable PlanetField m_planetField;
    mutable Sun         m_skySun;
    ObstacleField  m_field;
    ParticleSystem m_particles;
    ParticleEmitter m_damageSmoke;  // pours out when the hull is badly damaged
    HUD            m_hud;
    ScoreManager   m_score;

    float m_distance = 0.0f;      // world units travelled
    float m_scoreCarry = 0.0f;    // fractions of distance points
    float m_endTimer = 0.0f;      // counts down after the run has ended
    int   m_warnings = 0;     // lives lost
    int   m_level = 0;        // +1 every kPointsPerLevel points
    float m_rulesTime = -1.0f;  // seconds into the rules intro; below 0 = no intro
    bool  m_over = false;
    bool  m_paused = false;
    int   m_menuChoice = 0;   // which pause-menu line is selected
    Random m_random;          // slight pitch changes for repeated sounds

    static constexpr int kMaxWarnings = 3;  // lives
    static constexpr int kPointsPerLevel = 1500;
    static constexpr float kSecondsPerRule = 3.2f;
};

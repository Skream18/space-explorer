#pragma once
// =============================================================================
//  LaunchState - the ~40 second launch cinematic, between the title screen and
//  the flight. ENTER skips it at any time.
//
//  LaunchSequence decides WHAT happens WHEN; this screen turns that into
//  pictures: the stack, the pad, smoke and fire, the camera shots and text.
// =============================================================================

#include <memory>
#include <vector>

#include "camera/CinematicCamera.h"
#include "core/GameState.h"
#include "fx/ParticleEmitter.h"
#include "fx/ParticleSystem.h"
#include "objects/LaunchTower.h"
#include "objects/Planet.h"
#include "objects/Shuttle.h"
#include "objects/StackPart.h"
#include "objects/Sun.h"
#include "world/LaunchScenery.h"
#include "world/LaunchSequence.h"
#include "world/StarField.h"

class Booster;
class ExternalTank;

class LaunchState : public GameState
{
public:
    explicit LaunchState(GameContext& context);

    void Update(float deltaSeconds) override;
    void Draw() const override;
    const char* Name() const override { return "LaunchState"; }

private:
    void PlaySounds(int countdownBefore);
    void Step(float deltaSeconds);  // one tick of the cinematic
    void UpdateStack(float deltaSeconds);
    void HandleSeparations();
    void UpdateEffects(float deltaSeconds);
    void UpdateCamera();
    void DrawGround() const;
    void DrawOverlay() const;
    void GoToFlight();

    LaunchSequence  m_sequence;
    Shuttle         m_shuttle;

    // The tank and boosters, stored through their base class (polymorphism):
    // one loop updates and draws them all. The two raw pointers below only
    // LOOK at objects owned by this vector; they never delete anything.
    std::vector<std::unique_ptr<StackPart>> m_parts;
    ExternalTank* m_tank = nullptr;
    Booster*      m_boosters[2] = {nullptr, nullptr};

    LaunchTower     m_tower;
    LaunchScenery   m_scenery;
    CinematicCamera m_camera;
    StarField       m_stars;
    Sun             m_sun;
    Planet          m_earth;
    ParticleSystem  m_fx;
    ParticleEmitter m_boosterFlames[2];
    ParticleEmitter m_boosterSmoke[2];
    ParticleEmitter m_steam;

    float m_flash = 0.0f;  // white flash at booster separation
    bool  m_leaving = false;
    bool  m_fastForward = false;  // SHIFT held: the cinematic runs 4x faster
};

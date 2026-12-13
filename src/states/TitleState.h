#pragma once
// =============================================================================
//  TitleState - the first screen: the game's name, a slowly turning planet,
//  and "Press ENTER to start".
//
//  It inherits from GameState and fills in the functions GameState left empty
//  (Update, Draw, Name). The 'override' keyword asks the compiler to check that
//  we really are replacing a virtual function from the base class.
// =============================================================================

#include <vector>

#include "core/GameState.h"
#include "raylib.h"

class TitleState : public GameState
{
public:
    explicit TitleState(GameStateManager& manager);

    void Update(float deltaSeconds) override;
    void Draw() const override;
    const char* Name() const override { return "TitleState"; }

private:
    // One background star. A 'struct' is a class whose members are public by
    // default; we use it for plain bundles of data like this.
    struct Star
    {
        Vector2 position;    // 0..1 across and down the window (works at any size)
        float   radius;      // in pixels
        float   brightness;  // 0..1
        float   twinkle;     // phase offset so stars do not twinkle in sync
    };

    void DrawStars() const;
    void DrawPlanet() const;
    void DrawTexts() const;

    std::vector<Star> m_stars;
    Camera3D m_camera{};          // the 3D camera looking at the planet
    float    m_planetAngle = 0.0f;  // current spin, in degrees
    float    m_time = 0.0f;         // seconds since this screen appeared

    static constexpr int   kStarCount = 400;
    static constexpr float kPlanetSpinDegreesPerSecond = 6.0f;
};

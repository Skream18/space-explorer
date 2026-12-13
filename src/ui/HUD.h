#pragma once
// =============================================================================
//  HUD - "heads-up display": everything drawn flat on top of the 3D scene.
//  Thin white and light-blue lines, no glow.
// =============================================================================

#include <string>

#include "raylib.h"

class Shuttle;
class ObstacleField;

class HUD
{
public:
    void ShowMessage(const std::string& text, Color color);
    void Flash() { m_flash = 1.0f; }  // red screen flash when damaged
    void Update(float deltaSeconds);

    void Draw(const Shuttle& shuttle, const ObstacleField& field, const Camera3D& camera, int score, float distanceKm, int lives,
              int maxLives, int level) const;

private:
    void DrawAim(const Shuttle& shuttle, const Camera3D& camera) const;
    void DrawAstronautMarkers(const Shuttle& shuttle, const ObstacleField& field, const Camera3D& camera) const;

    std::string m_message;
    Color m_messageColor{};
    float m_messageTime = 0.0f;
    float m_flash = 0.0f;
};

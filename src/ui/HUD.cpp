#include "ui/HUD.h"

#include <algorithm>

#include "objects/Obstacle.h"
#include "objects/Shuttle.h"
#include "world/ObstacleField.h"
#include "raymath.h"

namespace
{
const Color kWhite = {235, 240, 245, 255};
const Color kBlue  = {150, 190, 225, 255};
const Color kAmber = {255, 190, 90, 255};

// A thin outlined bar with a label above it.
void DrawMeter(const char* label, int x, int y, int width, int text, float fraction, Color fill)
{
    DrawText(label, x, y, text, kBlue);
    const int barY = y + text + 4;
    DrawRectangleLines(x, barY, width, text / 2, kBlue);
    DrawRectangle(x + 2, barY + 2, static_cast<int>(static_cast<float>(width - 4) * fraction),
                  text / 2 - 4, fill);
}

}  // namespace

void HUD::ShowMessage(const std::string& text, Color color)
{
    m_message = text;
    m_messageColor = color;
    m_messageTime = 1.8f;
}

void HUD::Update(float deltaSeconds)
{
    m_messageTime = std::max(0.0f, m_messageTime - deltaSeconds);
    m_flash = std::max(0.0f, m_flash - deltaSeconds * 2.5f);
}

void HUD::DrawAim(const Shuttle& shuttle, const Camera3D& camera) const
{
    // Aim markers: two points straight ahead of the laser.
    const Vector3 ship = shuttle.Position();
    for (float ahead : {45.0f, 100.0f})
    {
        const Vector2 p = GetWorldToScreen({ship.x, ship.y, ship.z - ahead}, camera);
        DrawCircleLines(static_cast<int>(p.x), static_cast<int>(p.y), ahead < 60.0f ? 9.0f : 5.0f,
                        Fade(kWhite, 0.6f));
    }

}

void HUD::DrawAstronautMarkers(const Shuttle& shuttle, const ObstacleField& field, const Camera3D& camera) const
{
    // Green corner brackets around astronauts only: they are worth flying to.
    const Color green = {150, 230, 170, 255};
    const float shipZ = shuttle.Position().z;
    field.Obstacles().ForEachActive([&](const Obstacle& obstacle) {
        const Vector3 p = obstacle.Position();
        if (!obstacle.IsPickup() || p.z > shipZ || p.z < -260.0f) return;

        const Vector2 centre = GetWorldToScreen(p, camera);
        const Vector2 edge = GetWorldToScreen({p.x + obstacle.Radius(), p.y, p.z}, camera);
        const float half = std::max(12.0f, Vector2Distance(centre, edge) * 1.4f);
        const float arm = half * 0.4f;
        for (float sx : {-1.0f, 1.0f})
        {
            for (float sy : {-1.0f, 1.0f})
            {
                const Vector2 corner = {centre.x + sx * half, centre.y + sy * half};
                DrawLineV(corner, {corner.x - sx * arm, corner.y}, green);
                DrawLineV(corner, {corner.x, corner.y - sy * arm}, green);
            }
        }
        DrawText("RESCUE", static_cast<int>(centre.x - half), static_cast<int>(centre.y + half + 4.0f), 12, green);
    });
}

void HUD::Draw(const Shuttle& shuttle, const ObstacleField& field, const Camera3D& camera,
               int score, float distanceKm, int lives, int maxLives, int level) const
{
    const int width = GetScreenWidth();
    const int height = GetScreenHeight();
    const int text = height / 40;
    const int left = text * 2;
    const int top = height - text * 9;

    if (m_flash > 0.0f) DrawRectangle(0, 0, width, height, Fade(RED, 0.35f * m_flash));

    DrawAim(shuttle, camera);
    DrawAstronautMarkers(shuttle, field, camera);

    DrawText(TextFormat("SCORE  %i", score), left, text * 2, text * 3 / 2, kWhite);
    DrawText(TextFormat("LIVES  %i / %i", lives, maxLives), left, text * 4, text,
             lives < maxLives ? kAmber : kBlue);
    DrawText(TextFormat("LEVEL  %i", level + 1), left, text * 5 + 6, text, kBlue);

    DrawText(TextFormat("SPEED     %i km/h", static_cast<int>(shuttle.ForwardSpeed() * 36.0f)), left, top, text, kWhite);
    DrawText(TextFormat("DISTANCE  %i km", static_cast<int>(distanceKm)), left, top + text + 6, text, kWhite);

    const int meter = text * 9;
    const int y = top + text * 3;
    DrawMeter("HULL", left, y, meter, text, shuttle.Health() / Shuttle::kMaxHealth, kWhite);
    DrawMeter(shuttle.IsBoostLocked() ? "RECHARGING" : "BOOST", left + meter + text * 2, y, meter, text,
              shuttle.BoostFraction(), shuttle.IsBoostLocked() ? kAmber : kWhite);
    const LaserCannon& cannon = shuttle.Cannon();
    DrawMeter(cannon.IsOverheated() ? "OVERHEAT" : "LASER HEAT", left + (meter + text * 2) * 2, y, meter,
              text, cannon.Heat(), cannon.IsOverheated() ? kAmber : kWhite);

    if (m_messageTime > 0.0f)
    {
        const int size = text * 3 / 2;
        DrawText(m_message.c_str(), (width - MeasureText(m_message.c_str(), size)) / 2, height / 5, size,
                 Fade(m_messageColor, std::min(1.0f, m_messageTime)));
    }

    const char* help = "WASD: steer   SPACE: fire   SHIFT: boost   P: pause   M: mute";
    DrawText(help, width - MeasureText(help, text * 3 / 4) - left, height - text * 3 / 2, text * 3 / 4,
             Fade(kBlue, 0.7f));
}

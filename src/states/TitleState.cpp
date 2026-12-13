#include "states/TitleState.h"

#include <cmath>   // std::sin
#include <memory>  // std::make_unique

#include "core/GameStateManager.h"
#include "rlgl.h"  // low-level raylib drawing: lets us rotate what we draw next
#include "states/FlightState.h"
#include "util/Random.h"

namespace
{
// The game's colour scheme: thin white and light-blue lines on black.
const Color kTextWhite  = {235, 240, 245, 255};
const Color kLightBlue  = {150, 190, 225, 255};
const Color kPlanetBody = {14, 28, 52, 255};
}  // namespace

TitleState::TitleState(GameStateManager& manager)
    : GameState(manager)  // the base class must be built first
{
    // Scatter stars randomly. reserve() allocates memory once, up front.
    Random random;
    m_stars.reserve(kStarCount);
    for (int i = 0; i < kStarCount; ++i)
    {
        Star star{};
        star.position   = {random.Range(0.0f, 1.0f), random.Range(0.0f, 1.0f)};
        star.radius     = random.Chance(0.1f) ? 1.6f : 1.0f;  // a few bigger stars
        star.brightness = random.Range(0.25f, 1.0f);
        star.twinkle    = random.Range(0.0f, 6.28f);
        m_stars.push_back(star);
    }

    // A camera placed in front of the scene, looking at the middle of it.
    m_camera.position   = {0.0f, 0.0f, 10.0f};
    m_camera.target     = {0.0f, 0.0f, 0.0f};
    m_camera.up         = {0.0f, 1.0f, 0.0f};
    m_camera.fovy       = 45.0f;  // field of view, in degrees
    m_camera.projection = CAMERA_PERSPECTIVE;
}

void TitleState::Update(float deltaSeconds)
{
    m_time += deltaSeconds;
    m_planetAngle += kPlanetSpinDegreesPerSecond * deltaSeconds;

    // Ignore keys while the screen is fading, so one press cannot count twice.
    if (Manager().IsTransitioning())
    {
        return;
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
    {
        Manager().ChangeState(std::make_unique<FlightState>(Manager()));
    }
    else if (IsKeyPressed(KEY_ESCAPE))
    {
        Manager().RequestQuit();
    }
}

void TitleState::Draw() const
{
    ClearBackground(BLACK);
    DrawStars();
    DrawPlanet();
    DrawTexts();
}

void TitleState::DrawStars() const
{
    const float width  = static_cast<float>(GetScreenWidth());
    const float height = static_cast<float>(GetScreenHeight());

    for (const Star& star : m_stars)
    {
        // A gentle twinkle: brightness goes up and down a little over time.
        const float twinkle = 0.85f + 0.15f * std::sin(m_time * 1.5f + star.twinkle);
        const Vector2 pixel = {star.position.x * width, star.position.y * height};
        DrawCircleV(pixel, star.radius, Fade(kTextWhite, star.brightness * twinkle));
    }
}

void TitleState::DrawPlanet() const
{
    BeginMode3D(m_camera);

    // rlPushMatrix / rlPopMatrix save and restore the drawing position, so the
    // rotation below only affects the planet and nothing drawn afterwards.
    rlPushMatrix();
    rlTranslatef(3.4f, -1.6f, 0.0f);         // move to the lower right
    rlRotatef(23.5f, 0.0f, 0.0f, 1.0f);      // tilt the axis like Earth's
    rlRotatef(m_planetAngle, 0.0f, 1.0f, 0.0f);  // spin around that axis

    const Vector3 centre = {0.0f, 0.0f, 0.0f};
    DrawSphereEx(centre, 3.0f, 48, 48, kPlanetBody);
    DrawSphereWires(centre, 3.02f, 18, 36, Fade(kLightBlue, 0.30f));

    rlPopMatrix();
    EndMode3D();
}

void TitleState::DrawTexts() const
{
    const int width  = GetScreenWidth();
    const int height = GetScreenHeight();
    const int left   = width / 12;

    // Scale text with the window height so it looks right at any size.
    const int titleSize = height / 9;
    const int smallSize = height / 36;

    const int titleY = height / 3;
    DrawText("SPACE EXPLORE", left, titleY, titleSize, kTextWhite);

    // A thin line under the title, as wide as the title text.
    const int titleWidth = MeasureText("SPACE EXPLORE", titleSize);
    const int lineY = titleY + titleSize + smallSize / 2;
    DrawLine(left, lineY, left + titleWidth, lineY, kLightBlue);

    DrawText("A shuttle flight through the solar system", left, lineY + smallSize,
             smallSize, kLightBlue);

    // The prompt fades in and out (sin goes from -1 to 1; we map it to 0.25..1).
    const float pulse = 0.625f + 0.375f * std::sin(m_time * 3.0f);
    DrawText("Press ENTER to start", left, lineY + smallSize * 4, smallSize * 3 / 2,
             Fade(kTextWhite, pulse));

    DrawText("ESC to quit", left, height - smallSize * 2, smallSize, Fade(kLightBlue, 0.7f));
}

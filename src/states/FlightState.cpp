#include "states/FlightState.h"

#include <memory>  // std::make_unique

#include "core/GameStateManager.h"
#include "raylib.h"
#include "states/TitleState.h"

void FlightState::Update(float /*deltaSeconds*/)
{
    // (The parameter name is commented out because it is not used yet; this
    //  avoids an "unused parameter" warning.)
    if (Manager().IsTransitioning())
    {
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE))
    {
        Manager().ChangeState(std::make_unique<TitleState>(Manager()));
    }
}

void FlightState::Draw() const
{
    ClearBackground(BLACK);

    const int width  = GetScreenWidth();
    const int height = GetScreenHeight();
    const int size   = height / 24;

    const char* line1 = "FLIGHT - coming in milestone 2";
    const char* line2 = "Press ESC to return to the title screen";

    DrawText(line1, (width - MeasureText(line1, size)) / 2, height / 2 - size, size, RAYWHITE);
    DrawText(line2, (width - MeasureText(line2, size / 2)) / 2, height / 2 + size,
             size / 2, Color{150, 190, 225, 255});
}

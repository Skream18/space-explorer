#include "core/Window.h"

#include "raylib.h"

Window::Window(int width, int height, const std::string& title)
{
    // These "hints" must be set BEFORE the window is created.
    //   MSAA 4x   : smooths jagged edges on 3D models
    //   VSync     : syncs drawing with the monitor, so the picture does not tear
    //   Resizable : the player can drag the window to any size
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);

    InitWindow(width, height, title.c_str());

    SetWindowMinSize(800, 450);  // stop the window becoming too small to read
    SetTargetFPS(60);            // never run faster than 60 frames per second

    // By default raylib closes the window when ESC is pressed. We want each
    // screen of the game to decide what ESC does, so we switch that off.
    SetExitKey(KEY_NULL);

    // Make all file paths relative to the folder that holds the .exe, so
    // "assets/..." is found no matter where the game was started from.
    ChangeDirectory(GetApplicationDirectory());
}

Window::~Window()
{
    CloseWindow();
}

bool Window::ShouldClose() const
{
    return WindowShouldClose();
}

#pragma once
// =============================================================================
//  Window - owns the game window.
//
//  OOP idea: RAII ("Resource Acquisition Is Initialization").
//  The constructor opens the window and the destructor closes it. Because C++
//  always runs the destructor when an object goes away, the window can never be
//  left open by mistake, even if the program stops early.
// =============================================================================

#include <string>

class Window
{
public:
    // Opens a resizable window with anti-aliasing (MSAA 4x) and VSync.
    Window(int width, int height, const std::string& title);

    // Closes the window and releases the graphics context.
    ~Window();

    // A window is a unique resource: copying it would mean closing it twice.
    // "= delete" tells the compiler to refuse any attempt to copy.
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    // True when the user clicked the window's close button.
    bool ShouldClose() const;
};

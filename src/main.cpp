// =============================================================================
//  main.cpp - where the program starts.
//
//  Every C++ program begins in main(). Ours is deliberately tiny: it creates
//  one Game object and tells it to run. All the real work lives inside classes
//  (that is the object-oriented approach: the program is a set of objects that
//  each look after one job).
// =============================================================================

#include "core/Game.h"

#ifdef _WIN32
// Many laptops have two graphics chips: a weak built-in one and a powerful
// NVIDIA or AMD one. These two exported values ask the drivers to run the game
// on the powerful one. They are a Windows-only convention; other systems ignore
// this block entirely.
extern "C"
{
__declspec(dllexport) unsigned long NvOptimusEnablement = 1;
__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif

int main()
{
    Game game;   // the constructor opens the window and shows the title screen
    game.Run();  // loops until the player quits
    return 0;    // when 'game' goes out of scope its destructor closes the window
}

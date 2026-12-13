#pragma once
// =============================================================================
//  GameContext - the shared services every screen may need.
//
//  Instead of global variables (which any code could change from anywhere),
//  Game creates these services once and hands each screen a reference to this
//  small bundle. Each screen only sees what is in here.
// =============================================================================

class AssetManager;
class GameStateManager;
class PlanetLibrary;
class AudioManager;

struct GameContext
{
    GameStateManager& states;  // to switch screens or quit
    AssetManager&     assets;  // to load models and textures (loaded once, shared)
    PlanetLibrary&    planets; // planet looks, built once
    AudioManager&     audio;   // sound effects and loops
};

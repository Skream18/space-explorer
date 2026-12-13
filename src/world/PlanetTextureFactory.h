#pragma once
// =============================================================================
//  PlanetTextureFactory - paints planet surfaces in code, used when there is no
//  texture file. It uses "noise": smooth randomness that looks natural.
// =============================================================================

#include "raylib.h"

enum class PlanetKind { Earth, Mars, Jupiter, Saturn, Moon };

namespace PlanetTextureFactory
{
// Each function returns a new Image; free it with UnloadImage().
Image Surface(PlanetKind kind);
Image EarthClouds();
Image SunSurface();
Image SaturnRing();  // a thin strip: left = inner edge, right = outer edge
}

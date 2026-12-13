#pragma once
// RockMeshFactory - builds lumpy rock shapes in code, so asteroids vary.

#include "raylib.h"

namespace RockMeshFactory
{
// A sphere of radius ~1 pushed in and out into an irregular rock.
// The same 'seed' always gives the same rock.
Mesh Build(unsigned int seed);
}

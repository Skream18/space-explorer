# SPACE EXPLORE

A 3D space shuttle game written in **C++17** with the **raylib** library (no game engine).
Launch the shuttle from Earth, then fly through space: shoot the asteroids, but protect the
satellites, CubeSats and astronauts drifting in your path.

> **Status: milestone 2 of 7.** Title screen, then free flight: the NASA shuttle model (or a
> built-in fallback) with smooth steering, banking, boost, a chase camera and a starfield.
> Obstacles, the laser and scoring arrive in milestone 3.

## Build and run (Windows)

You need:
- **Visual Studio 2022 or 2026** (the free Community edition or the Build Tools), with the
  **"Desktop development with C++"** workload. It includes the compiler and CMake.
- **Git**.
- An internet connection the **first** time you build (CMake downloads raylib 5.5 by itself).

Steps:
1. Open **"Developer PowerShell for VS"** from the Start menu (this puts `cmake` on the PATH).
2. Go to the project folder:
   ```powershell
   cd C:\path\to\space-explorer
   ```
3. Configure (only needed once; the first run takes a couple of minutes):
   ```powershell
   cmake -B build
   ```
4. Build:
   ```powershell
   cmake --build build --config Release
   ```
5. Run:
   ```powershell
   .\build\Release\space_explore.exe
   ```

**MinGW / Linux / macOS:** the same `cmake -B build` and `cmake --build build` commands work;
the program is then at `build/space_explore` (no `Release` folder).

The build copies the `assets/` folder next to the program automatically, so just rebuild after
adding a model or texture.

## Controls (so far)

| Key | Action |
|---|---|
| ENTER | Start (title screen) |
| W / S or Up / Down | Climb / dive |
| A / D or Left / Right | Move left / right (the shuttle banks into the turn) |
| Left Shift (hold) | Boost: faster, bigger flames, drains the boost meter |
| ESC | Quit (title screen) / back to title (flight screen) |
| F3 | Show or hide the frame rate |

## Project structure

```
CMakeLists.txt         build script (downloads raylib automatically)
assets/                models, textures, sounds, shaders (copied next to the .exe)
src/main.cpp           program entry point: creates a Game and runs it
src/core/              Game, Window, GameState, GameStateManager, GameContext,
                       AssetManager, ModelResource
src/states/            one class per screen: TitleState, FlightState (more to come)
src/objects/           things in the 3D world: GameObject (base), Shuttle
src/camera/            CameraController (interface), ChaseCamera
src/world/             StarField, SpaceDust
src/util/              small helpers: Random, MathUtils
```

## OOP concepts used and where

This section grows with each milestone.

| Concept | What it means | Where in the code |
|---|---|---|
| **Classes and objects** | Data and the functions that work on it, kept together | Every file; `main()` only creates a `Game` |
| **Encapsulation** | Data is `private`; other code uses public functions | `GameStateManager` hides its fade logic; `Random` hides `<random>` |
| **Abstraction** | A base class says *what* can be done, not *how* | `GameState`, `GameObject` (`src/objects/GameObject.h`) have pure virtual `Update()` and `Draw()` |
| **Interface** | An abstract class with only pure virtual functions | `CameraController` (`src/camera/CameraController.h`), implemented by `ChaseCamera` |
| **Inheritance** | A class built on top of another | `TitleState`, `FlightState` from `GameState`; `Shuttle` from `GameObject`; `ChaseCamera` from `CameraController` |
| **Polymorphism** | One call, different behaviour depending on the real object | `GameStateManager` calls `m_current->Update()` without knowing which screen it is; `Shuttle::Update/Draw` are `override`s |
| **Composition** | An object made of other objects | `Game` owns `Window`, `AssetManager`, `GameStateManager`; `FlightState` owns a `Shuttle`, `ChaseCamera`, `StarField`, `SpaceDust` |
| **RAII** | A resource is opened in a constructor and released in the destructor | `Window` (the game window), `ModelResource` (a model on the graphics card) |
| **Smart pointers** | Memory freed automatically, no `delete` | `std::unique_ptr` in `GameStateManager` and `AssetManager` |
| **Non-owning references** | Using an object without owning it | `ChaseCamera` holds `const Shuttle&`; `Shuttle` holds `const ModelResource*` from the `AssetManager` |
| **Const-correctness** | Functions that only read are marked `const` | `Draw() const`, getters such as `Shuttle::ForwardSpeed() const` |
| **Deleted copy operations** | Prevents copying things that must be unique | `Window`, `GameState`, `ModelResource`, `AssetManager` |
| **Separation of concerns** | Each class has one job | `FlightState` reads the keyboard into `ShuttleControls`; `Shuttle` only applies them |
| **STL containers** | Standard library collections | `std::vector` (stars, dust), `std::unordered_map` (asset cache) |
| **Design pattern: State** | Each screen is an object; the manager switches between them | `src/core/` + `src/states/` |

## Assets and fallbacks

| File | Used for | If it is missing |
|---|---|---|
| `assets/models/shuttle.glb` | Player shuttle | A shuttle built from simple shapes in code |

The game never crashes on a missing asset; it prints a `WARNING: ASSETS: ...` line in the
console and uses the fallback.

### Where the shuttle model comes from

NASA's free 3D model **"Space Shuttle (D)"** from
[NASA 3D Resources](https://github.com/nasa/NASA-3D-Resources/tree/master/3D%20Models/Space%20Shuttle%20(D)).
The original file uses Draco mesh compression and WebP textures, which raylib cannot read, so it
was converted once to a plain `.glb` with PNG textures (using the free
[glTF-Transform](https://gltf-transform.dev/) tool). The game turns and scales it at load time
(`Shuttle.cpp`, `m_modelFix`). This model has no engine bells, so the game draws them.

## Credits

- [raylib](https://www.raylib.com/) by Ramon Santamaria and contributors (zlib licence).
- Space Shuttle 3D model: [NASA 3D Resources](https://nasa3d.arc.nasa.gov/) (free to use; see
  NASA's [media usage guidelines](https://www.nasa.gov/nasa-brand-center/images-and-media/)).
  Not endorsed by NASA.

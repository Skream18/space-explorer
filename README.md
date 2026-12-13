# SPACE EXPLORE

A 3D space shuttle game written in **C++17** with the **raylib** library (no game engine).
Launch the shuttle from Earth, then fly through space: shoot the asteroids, but protect the
satellites, CubeSats and astronauts drifting in your path.

The game has a title screen, a 40-second launch cinematic (countdown, liftoff, booster and
tank separation, orbit; ENTER skips it), the flight itself, and a game-over screen with a saved
best score. All sound is generated in code.

## How to play

After the launch, three rules appear one after another (ENTER skips them):

| Object | Fly into it | Shoot it |
|---|---|---|
| Asteroid | hull damage | small: 1 hit, medium: 3 hits, large: 5 hits. Glowing cracks open as it weakens |
| Astronaut (green RESCUE brackets) | **rescued: +300 points** | lose 10% of your points |
| Satellite, CubeSat | hull damage and lose a life | lose 10% of your points |

You have **3 lives** (lost by flying into satellites) and a hull that rocks damage. The run ends when
either runs out. You score 1 point per km, points for each rock destroyed, and 25 for a near miss.

**Levels:** every 1500 points the game gets 10% faster and asteroids arrive more often.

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

**MinGW (for example from MSYS2):** with MinGW's `bin` folder on the PATH:
```powershell
cmake -B build-mingw -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build-mingw
.\build-mingw\space_explore.exe
```
The MinGW build links its C++ runtime into the `.exe`, so it runs without extra DLLs.

**Linux / macOS:** the same `cmake -B build` and `cmake --build build` commands should work (raylib
supports both), but they have not been tested for this project. The program is then at
`build/space_explore`.

The build copies the `assets/` folder next to the program automatically, so just rebuild after
adding a model or texture.

## Controls

| Key | Action |
|---|---|
| ENTER | Start (title screen) / skip the launch cinematic / skip the rules |
| Left Shift (hold, launch) | Fast-forward the launch cinematic (4x) |
| W / S or Up / Down | Climb / dive |
| A / D or Left / Right | Move left / right (the shuttle banks into the turn) |
| Left Shift (hold, flight) | Boost: faster, bigger flames, drains the boost meter. If the meter runs empty, boost is locked until it has fully recharged |
| SPACE (hold) | Fire the laser (it overheats if held too long) |
| P or ESC (in flight) | Pause menu: resume, restart or quit to the title |
| M | Mute or unmute all sound |
| R | Restart (game-over screen) |
| ESC | Quit (title and game-over screens) |
| F3 | Show or hide the frame rate |

## Project structure

```
CMakeLists.txt         build script (downloads raylib automatically)
assets/                models, textures, sounds, shaders (copied next to the .exe)
src/main.cpp           program entry point: creates a Game and runs it
src/core/              Game, Window, GameState, GameStateManager, GameContext,
                       AssetManager, ModelResource, TextureResource
src/states/            one class per screen: TitleState, LaunchState, FlightState, GameOverState
src/objects/           GameObject (base), Shuttle, Obstacle, Asteroid, ProtectedObject,
                       Satellite, CubeSat, Astronaut, LaserBolt, HitResult, Planet, Sun,
                       StackPart, ExternalTank, Booster, LaunchTower
src/weapons/           LaserCannon
src/fx/                ParticleSystem, ParticleEmitter, Effects
src/ui/                HUD
src/systems/           ScoreManager, AudioManager
src/camera/            CameraController (interface), ChaseCamera, CinematicCamera
src/world/             ObstacleField, RockMeshFactory, StarField, SpaceDust, PlanetField,
                       PlanetLibrary, PlanetTextureFactory, PlanetMeshFactory, LaunchSequence,
                       LaunchScenery
src/util/              small helpers: Random, MathUtils, ObjectPool<T>, ModelFit, Lighting
```

## OOP concepts used and where

This section grows with each milestone.

| Concept | What it means | Where in the code |
|---|---|---|
| **Classes and objects** | Data and the functions that work on it, kept together | Every file; `main()` only creates a `Game` |
| **Encapsulation** | Data is `private`; other code uses public functions | `GameStateManager` hides its fade logic; `Random` hides `<random>` |
| **Abstraction** | A base class says *what* can be done, not *how* | `GameState`, `GameObject` (`src/objects/GameObject.h`) have pure virtual `Update()` and `Draw()` |
| **Interface** | An abstract class with only pure virtual functions | `CameraController` (`src/camera/CameraController.h`), implemented by `ChaseCamera` and `CinematicCamera` |
| **Inheritance** | A class built on top of another | `TitleState`, `FlightState` from `GameState`; `Shuttle` from `GameObject`; `ChaseCamera` from `CameraController` |
| **Polymorphism** | One call, different behaviour depending on the real object | `GameStateManager` calls `m_current->Update()` without knowing which screen it is; `Shuttle::Update/Draw` are `override`s |
| **Composition** | An object made of other objects | `Game` owns `Window`, `AssetManager`, `GameStateManager`; `FlightState` owns a `Shuttle`, `ChaseCamera`, `StarField`, `SpaceDust` |
| **RAII** | A resource is opened in a constructor and released in the destructor | `Window` (the game window), `ModelResource` (a model on the graphics card) |
| **Smart pointers** | Memory freed automatically, no `delete` | `std::unique_ptr` in `GameStateManager` and `AssetManager` |
| **Non-owning references** | Using an object without owning it | `ChaseCamera` holds `const Shuttle&`; `Shuttle` holds `const ModelResource*` from the `AssetManager` |
| **Const-correctness** | Functions that only read are marked `const` | `Draw() const`, getters such as `Shuttle::ForwardSpeed() const` |
| **Deleted copy operations** | Prevents copying things that must be unique | `Window`, `GameState`, `ModelResource`, `AssetManager` |
| **Separation of concerns** | Each class has one job | `FlightState` reads the keyboard into `ShuttleControls`; `Shuttle` only applies them |
| **Multi-level inheritance** | A family tree of classes | `GameObject` -> `Obstacle` -> `ProtectedObject` -> `Satellite` / `CubeSat` / `Astronaut` |
| **Runtime polymorphism** | The same call does different things | `OnCollision()` on an `Obstacle&`: a rock damages the hull, a satellite costs a life, an astronaut (`Astronaut::OnCollision` override) gives bonus points |
| **Calling the base version** | A derived class adds to the base behaviour | `Asteroid::Draw()` calls `Obstacle::Draw()`, then draws its cracks |
| **Templates** | One class that works for many types | `ObjectPool<T>` holds obstacles and laser bolts |
| **Object pooling** | Reuse objects instead of creating them | `ObstacleField`, `LaserCannon`, `ParticleSystem` |
| **Operator overloading** | Custom meaning for an operator | `HitResult::operator+=` |
| **Reuse through composition** | One class used in several places | `ParticleSystem` + `ParticleEmitter` make the engine flames (`Shuttle`), smoke and explosions (`FlightState`) |
| **Polymorphic containers** | Different classes in one list, used through their base | `LaunchState` keeps the tank and boosters in a `std::vector<std::unique_ptr<StackPart>>` and updates/draws them in one loop |
| **Separating data from presentation** | Logic and drawing in different classes | `LaunchSequence` is the timeline (what happens when); `LaunchState` only shows it |
| **Templates (functions)** | One function that works with any callable | `Synthesise()` in `AudioManager.cpp` takes any "sample" function and turns it into a sound |
| **STL containers** | Standard library collections | `std::vector` (stars, dust), `std::unordered_map` (asset cache) |
| **Design pattern: State** | Each screen is an object; the manager switches between them | `src/core/` + `src/states/` |

## Sound

There are no sound files. `AudioManager` calculates every sound when the game starts, sample by
sample, like a synthesiser:

| Sound | How it is made |
|---|---|
| Countdown beep | A pure 880 Hz sine wave |
| Laser | A square wave sweeping quickly downwards |
| Rock hit | A burst of random noise that dies away |
| Explosion, rocket roar, engine | "Brown" noise (a random walk) for a deep rumble |
| Mission warning | Two alternating tones |
| Stage separation | A low thump plus a hiss |

If the computer has no audio device the game prints a warning and runs silently.

## Assets and fallbacks

| File in `assets/` | Used for | If it is missing |
|---|---|---|
| `models/shuttle.glb` | Player shuttle | Shuttle built from shapes in code |
| `models/asteroid.glb` | Some asteroids (NASA "1999 RQ36", Bennu) | Rocks generated in code (also used for the rest) |
| `models/hubble.glb`, `tdrs.glb` | Satellites | Box with solar panels |
| `models/cubesat1.glb`, `cubesat2.glb` | CubeSats | Small cube |
| `models/astronaut.glb` | Astronaut | Simple figure |
| `models/tank.glb` | External tank (launch) | Orange cylinder |
| `models/booster.glb` | Solid rocket boosters (launch) | White cylinders |
| `shaders/lit.vs`, `lit.fs` | Sunlight on models | Models are drawn unlit |
| `shaders/planet.vs`, `planet.fs`, `clouds.fs`, `atmosphere.fs` | Planet lighting, clouds, halo | Plain drawing, no halo |
| `textures/earth_day.jpg`, `earth_clouds.png`, `mars.jpg`, `jupiter.jpg`, `saturn.jpg`, `saturn_ring.png`, `moon.jpg`, `sun.jpg` | Planet surfaces (optional, none included) | Painted in code with noise |

To use real planet images, put files with those names in `assets/textures/` and rebuild. They
should be "equirectangular" maps (twice as wide as tall). Solar System Scope offers such maps;
check the licence and credit it here.

The game never crashes on a missing asset; it prints a `WARNING: ASSETS: ...` line and uses the
fallback.

### Where the models come from

All are from [NASA 3D Resources](https://github.com/nasa/NASA-3D-Resources/tree/master/3D%20Models).
The originals use compression or texture formats raylib cannot read, so each was converted once to
a plain `.glb` with PNG textures (using [glTF-Transform](https://gltf-transform.dev/)). The shuttle
is "Space Shuttle (D)" with its two cargo bay door files merged in (their texture images were not
published, so the doors are plain white). It has no engine bells, so the game draws them. The tank and boosters are "External tank" and
"Solid Rocket Booster" from the "Space Shuttle Parts" folder. The launch pad and tower are built in code.

## Credits

- [raylib](https://www.raylib.com/) by Ramon Santamaria and contributors (zlib licence).
- 3D models: [NASA 3D Resources](https://nasa3d.arc.nasa.gov/) (free to use; see
  NASA's [media usage guidelines](https://www.nasa.gov/nasa-brand-center/images-and-media/)).
  Not endorsed by NASA.

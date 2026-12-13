# SPACE EXPLORE

A 3D space shuttle game written in **C++17** with the **raylib** library (no game engine).
Launch the shuttle from Earth, then fly through space: shoot the asteroids, but protect the
satellites, CubeSats and astronauts drifting in your path.

> **Status: milestone 1 of 7.** The window, game loop, screen manager and title screen work.
> ENTER opens a placeholder flight screen. Gameplay arrives in milestones 2 and 3.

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
| ESC | Quit (title screen) / back to title (flight screen) |
| F3 | Show or hide the frame rate |

## Project structure

```
CMakeLists.txt         build script (downloads raylib automatically)
assets/                models, textures, sounds, shaders (copied next to the .exe)
src/main.cpp           program entry point: creates a Game and runs it
src/core/              Game, Window, GameState, GameStateManager
src/states/            one class per screen: TitleState, FlightState (more to come)
src/util/              small helpers: Random
```

## OOP concepts used and where

This section grows with each milestone.

| Concept | What it means | Where in the code |
|---|---|---|
| **Classes and objects** | Data and the functions that work on it, kept together | Every file; `main()` only creates a `Game` |
| **Encapsulation** | Data is `private`; other code uses public functions | `GameStateManager` hides its fade logic; `Random` hides `<random>` |
| **Abstraction** | A base class says *what* can be done, not *how* | `GameState` (`src/core/GameState.h`) has pure virtual `Update()` and `Draw()` |
| **Inheritance** | A class built on top of another | `TitleState` and `FlightState` inherit from `GameState` |
| **Polymorphism** | One call, different behaviour depending on the real object | `GameStateManager` calls `m_current->Update()` without knowing which screen it is |
| **Composition** | An object made of other objects | `Game` owns a `Window` and a `GameStateManager` |
| **RAII** | A resource is opened in a constructor and released in the destructor | `Window` opens and closes the game window |
| **Smart pointers** | Memory freed automatically, no `delete` | `std::unique_ptr<GameState>` in `GameStateManager` |
| **Const-correctness** | Functions that only read are marked `const` | `Draw() const`, `QuitRequested() const` |
| **Deleted copy operations** | Prevents copying things that must be unique | `Window` and `GameState` |
| **Design pattern: State** | Each screen is an object; the manager switches between them | `src/core/` + `src/states/` |

## Credits

- [raylib](https://www.raylib.com/) by Ramon Santamaria and contributors (zlib licence).

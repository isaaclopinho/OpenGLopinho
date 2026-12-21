# OpenGLopinho

> Game Engine made with OpenGL and SDL for 3D rendering;

## Build (Windows)

Requirements: Visual Studio 2022 (C++ workload), CMake 3.25+ and [vcpkg](https://github.com/microsoft/vcpkg).
Dependencies are listed in `vcpkg.json` and installed automatically on the first configure.

1. Point CMake at vcpkg, either by setting the `VCPKG_ROOT` environment variable or with a local
   `CMakeUserPresets.json` (not versioned):

   ```json
   {
     "version": 6,
     "configurePresets": [
       { "name": "local", "inherits": "default", "environment": { "VCPKG_ROOT": "D:/vcpkg" } }
     ],
     "buildPresets": [
       { "name": "local-debug", "configurePreset": "local", "configuration": "Debug" }
     ]
   }
   ```

2. Configure and build:

   ```
   cmake --preset local          # or: cmake --preset default, with VCPKG_ROOT set
   cmake --build --preset local-debug
   ```

3. Run `build\Debug\Shogun.exe`, from any folder: in development builds the assets are read
   from the source tree.

   For playing and testing, prefer the optimized build with debug symbols, which loads levels
   several times faster: `cmake --build --preset local-relwithdebinfo`, then
   `build\RelWithDebInfo\Shogun.exe`.

4. To make a folder that runs on its own (executable, DLLs and assets):
   `cmake --install build --config RelWithDebInfo --prefix dist`. The game looks for its assets
   next to the executable first.

### Controls

| Action | Keyboard / mouse | Controller |
|---|---|---|
| Move (relative to the camera) | W A S D | Left stick (a little: walk) |
| Sprint | Shift | LB / left stick click |
| Jump (hold for a higher jump) | Space | A |
| Attack (press again to chain the combo) | K, J or left click | X |
| Turn the camera | Mouse or ← → | Right stick |
| Pause (continue / back to the menu) | Esc | Start |
| Fullscreen | F11 or Alt+Enter | |

### Running

- **Esc**, **Space** or **Enter** skip the intro videos.
- Command-line options start directly at a stage, skipping the videos:
  `--menu`, `--level` or `--boss` (e.g. `build\RelWithDebInfo\Shogun.exe --level`).
- `--dev` enables the debug keys: O kills every enemy (or the boss), H loses HP, P prints the
  player position; in the boss level M makes the boss shoot.
- On laptops with two GPUs the game asks the driver for the dedicated one; the console prints
  which GPU OpenGL is using (`OpenGL: ... on <GPU>`).

## Project layout

| Folder | Contents |
|---|---|
| `engine/` | The engine (static library): window and main loop, states, rendering, physics, audio, input, video. Knows nothing about the game. |
| `game/` | The game (static library + `main.cpp`): states (intro, menu, level, boss), player, enemies, boss, HUD, pause menu, loading screen. |
| `third_party/` | Code from other projects, kept as it came (theoraplay). |
| `shaders/` | GLSL shaders. |
| `models/<name>/` | One folder per model: `<name>.dae` and its textures, `<name>_diffuse.png`, `_normal`, `_specular`, `_emissive` (models with several materials: `<name>_material_<n>_<map>.png`). |
| `img/` | Images by use: `hud/`, `menu/`, `particles/`, `skybox/<day or night>/`, `default_material/`. |
| `sounds/`, `music/`, `videos/` | Sound effects, music tracks and cutscenes. |

Asset files are lowercase with underscores; numbered sequences use `_<n>` (`sword_1.wav`,
`frame_12.png`). Paths in the code are relative to the repository root (`"models/player/player.dae"`).

## Code style

Same conventions as the SDL_Engine project:

- Every file starts with a comment naming it (and, for headers, what it is for); headers use
  `#ifndef NAME_H_` guards (`GAME_NAME_H_` in `game/`).
- Includes in groups: own header, standard library, other libraries, project headers.
- Types and functions in PascalCase, variables and members in camelCase, constants and
  `enum` values in UPPER_CASE; no `using namespace`; type checks with `Is<T>()` / `As<T>()`.
- Formatting: `.clang-format` (tabs, braces always). Run
  `clang-format -i engine/*.h engine/*.cpp game/*.h game/*.cpp` (it comes with Visual Studio).
- `.clang-tidy` holds the naming and modernize checks. To run them, generate a
  `compile_commands.json` with the Ninja generator (from a VS developer prompt) and run
  `clang-tidy -p <build dir> <file>`.

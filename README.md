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

3. Run `build\Debug\OpenGLopinho.exe` with `Project1\` as the working directory (it loads `res\` and
   `shaders\` from there). In Visual Studio this is already set as the debugger working directory.

   For playing and testing, prefer the optimized build with debug symbols, which loads levels
   several times faster: `cmake --build --preset local-relwithdebinfo`, then
   `build\RelWithDebInfo\OpenGLopinho.exe`.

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
  `--menu`, `--level` or `--boss` (e.g. `..\build\RelWithDebInfo\OpenGLopinho.exe --level`).
- `--dev` enables the debug keys: O kills every enemy (or the boss), H loses HP, P prints the
  player position; in the boss level M makes the boss shoot.
- On laptops with two GPUs the game asks the driver for the dedicated one; the console prints
  which GPU OpenGL is using (`OpenGL: ... on <GPU>`).

## Modernization checks

`.clang-tidy` holds the modernize checks applied to the code. To run them, generate a
`compile_commands.json` with the Ninja generator (from a VS developer prompt) and run
`clang-tidy -p <build dir> <file>`.

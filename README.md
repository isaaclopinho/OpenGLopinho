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

## Modernization checks

`.clang-tidy` holds the modernize checks applied to the code. To run them, generate a
`compile_commands.json` with the Ninja generator (from a VS developer prompt) and run
`clang-tidy -p <build dir> <file>`.

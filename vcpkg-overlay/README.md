# vcpkg overlay ports

Ports used instead of vcpkg's own (set in `CMakePresets.json` via `VCPKG_OVERLAY_PORTS`).

- **assimp** 6.0.6, from vcpkg's port, plus `fix-collada-vcount-leading-whitespace.patch`:
  assimp's Collada importer read a `<vcount>` that starts with whitespace as a leading 0,
  which shifted every vertex's bone weights by one vertex. All the game's animated models
  (`res/hans`, `res/pet-01`, `res/boss`) are written that way, so their animations showed
  spikes. Drop this overlay once vcpkg ships an assimp with the fix.

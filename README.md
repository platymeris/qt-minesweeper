# Qt Minesweeper

Small Minesweeper desktop prototype written in C++17 with Qt Widgets.

The project includes:

- grid-based UI;
- randomized mine placement;
- adjacent-mine calculation;
- recursive cell reveal;
- game-over state and reset flow.

## Build

```bash
cmake -S . -B build
cmake --build build
```

If Qt is installed outside the default CMake search path, pass `CMAKE_PREFIX_PATH`, for example:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/macos
cmake --build build
```

## Notes

This repository is a cleaned public version of a small educational C++/Qt game prototype.

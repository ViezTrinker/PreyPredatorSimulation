# Prey / Predator Simulation

A C++ predator-prey ecosystem simulation built with [olcPixelGameEngine](https://github.com/OneLoneCoder/olcPixelGameEngine).

## Build (Windows, CMake)

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\PreyPredatorSimulation.exe
```

Requirements: CMake 3.20+, a C++17 compiler (Visual Studio or MinGW).

## Controls

| Key | Action |
|-----|--------|
| `P` | Spawn prey at mouse (random stats) |
| `Shift+P` | Kill random prey |
| `O` | Spawn predator at mouse (random stats) |
| `Shift+O` | Kill random predator |
| `F` | Spawn fruit at mouse |
| `Shift+F` | Kill random fruit |
| `R` or **Reset** button | Reset simulation |

## Simulation rules

- **Prey** seek fruit within their sight radius; **predators** hunt prey.
- **Energy** increases when eating, decreases when moving or fighting. Creatures die at 0 energy.
- **Reproduction** occurs when energy exceeds the threshold; offspring inherit mutated parent stats.
- New **fruit** spawns randomly every second.

The right panel shows live counts, average stat tables, and time-series plots.

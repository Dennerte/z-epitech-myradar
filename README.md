# My Radar

A C and CSFML air-traffic simulation. It loads a scenario, moves aircraft across a 2D map, displays control towers, and checks for aircraft collisions. The code separates scenario loading, movement, collision handling, spatial partitioning, and drawing.

Completed as part of the Epitech Barcelona minor.

## Techniques covered

- Spatial partitioning into map quadrants as a collision-check optimization technique. The current implementation iterates all four quadrants and skips collision checks for aircraft inside control-tower coverage.
- Scenario parsing, aircraft movement, and hitbox intersection checks in C and CSFML.

## Build and run

From the repository root in a Linux shell, with Make, Clang, and the CSFML development libraries installed:

```sh
make
printf 'A 100 100 800 600 100 0\nT 400 300 120\n' > scenario.txt
./my_radar scenario.txt
```

Run from the repository root so the simulation can find `assets/`. Press Esc to quit.

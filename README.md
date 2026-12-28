# Lattice Boltzmann Method

A header-only, C++20 Lattice Boltzmann library built around interchangeable policies (velocity sets, equilibria, collision operators, forcing schemes, boundary conditions), together with a suite of validated flow cases.

*C++20 - header-only - OpenMP*

## Gallery

<table>
  <tr>
    <td><img src="media/obstructed_duct_2d_circle.gif" width="480" alt="Vortex shedding behind a circular obstacle"></td>
    <td><img src="media/taylor_green_vortex_3d.gif" width="380" alt="Taylor-Green vortex, 3D"></td>
  </tr>
  <tr>
    <td align="center"><sub>Vortex shedding behind a circular obstacle - 2D obstructed duct, unsteady regime.</sub></td>
    <td align="center"><sub>Taylor-Green vortex decay - 3D.</sub></td>
  </tr>
</table>

## Overview

This library separates the physics and numerics of the Lattice Boltzmann method into independent, composable pieces, expressed as C++20 concepts: the velocity set, the equilibrium policy, the collision operator, the forcing scheme, the grid layout, and the boundary conditions are all template parameters that plug into a single `MonophaseSolver`. New combinations (a new collision operator, a new flow case, a new velocity set) are added without touching the solver itself.

On top of the core library sits a simulations suite: a set of flow cases, each with an analytical or reference solution, used both as usage examples and as a validation / convergence-testing harness.

## Features

- **Velocity sets**: D1Q3, D2Q5, D2Q9, D3Q7, D3Q15, D3Q19, D3Q27.
- **Equilibria**: standard BGK equilibrium and an incompressible (reference-density) variant.
- **Collision operators**: SRT and TRT, with selectable TRT magic-number presets (straight/diagonal wall, best stability, scalar transport, porous media, advection-dominated).
- **Forcing**: Guo forcing scheme, pluggable against any collision operator.
- **Boundary conditions**: static (periodic, halfway bounce-back) and dynamic (halfway bounce-back with momentum exchange) conditions, plus solid/masked interior regions for obstacles.
- **Grid layouts**: Cartesian and block layouts.
- **Convergence-driven runs**: fixed-iteration (unsteady) and plateau/tolerance-based steady-state runs, with pluggable convergence criteria (field- or velocity-based).
- **Postprocessing**: L1 / L2 / L-infinity error norms against exact solutions, convergence-rate reporting, and VTK (.vti/.pvd) export for ParaView.
- **Parallelism**: OpenMP, switched on automatically above a configurable grid-size threshold, if running with a suitable CMake preset.

## Validated cases

| Case | Dim. | Validation |
| --- | --- | --- |
| Acoustic wave | 1D | exact solution (1D sanity check) |
| Plane Poiseuille | 2D/3D | exact solution |
| Couette | 2D/3D | exact solution |
| Mixed Couette-Poiseuille | 2D/3D | exact solution |
| Hagen-Poiseuille | 3D | exact solution |
| Duct flow | 2D/3D | exact/reference solution (truncated Fourier series) |
| Lid-driven cavity | 2D/3D | qualitative (not yet validated against reference data) |
| Taylor-Green vortex (2D) | 2D | exact solution |
| Taylor-Green vortex (3D) | 3D | qualitative (not yet validated against reference data) |
| Obstructed duct (L¹/L²/L∞ obstacle†) | 2D/3D | qualitative (vortex shedding) |

†Obstacle shapes are norm balls: L¹ = diamond/octahedron, L² = circle/sphere, L∞ = square/cube (2D/3D).

## Quick example

```cpp
// Obstructed 2D Duct Flow - Circle Obstacle - Steady State Run

#include <lbm/velocity/sets/sets_2d.hpp>
#include <sim/app/obstructed_duct_runs.hpp>

int main () {
    using VS = lbm::velocity::D2Q9;
    sim::app::runObstructedDuctL2ForwardSteadyState<VS>();
    return 0;
}
```

Every case follows the same shape: pick a velocity set, pick a run entry point from `sim::app`, run. Physics (Reynolds number), lattice size, forcing velocity, and convergence settings all have sensible defaults and can be overridden explicitly where needed. See `sim/cases/` for the detailed case-specific implementation, or `sim/app/` for the corresponding run parameters.

## Performance

Example run - obstructed 2D duct flow, D2Q9, TRT (best-stability magic number) with Guo forcing, Re = 1000, 256x512 lattice with a circular obstacle (\~1.15M active fluid nodes), OpenMP enabled:

```
Converged at iteration 840000 (plateau criterion, L2 velocity norm)
Elapsed time: 4074.97 s - 26.36 MLUPS
```

*(Hardware: 11th Gen Intel(R) Core(TM) i7-1165G7 @ 2.80GHz / 4 Cores.)*

## Building

The core library (`include/lbm`) is header-only and requires a C++20 compiler and OpenMP. It depends on `tbx`, a separate internal toolbox project shared across projects, for I/O and linear-algebra helpers - this needs to be available on the include path as well.

The simulations suite (`simulations/`) builds a set of standalone executables, one per flow case, via CMake.

To build and run a single case (from the repo root; the path separators below are for Windows/PowerShell):

```
cmake --preset openmp/release
cmake --build --preset openmp/release --target obstructed_duct_2d_diamond_unsteady -j
.\build\openmp\release\bin\obstructed_duct_2d_diamond_unsteady
```

Other presets (debug/release, serial/OpenMP) are listed with `cmake --list-presets`; the targets available for a given preset, with `cmake --build --preset <preset> --target help`.

## Python tools - MRT Code Generation

The python tools (`tools\python`) contain an mrt module, with tabulated SimPy mrt matrices and a chain to directly generate the code that should be implemented (WIP). The columns of the matrices are reordered accordingly to the pairwise direction ordering of the velocity sets implementation inside `lbm::velocity`.

**Note**: the mrt developed lines still require careful implementation to avoid repeated expensive divisions.

To setup the python project and generate an MRT C++ code, run:

```
tools\python\setup-venv.ps1             (or .\setup-venv.ps1 from tools\python)
tools\python\.venv\Scripts\Activate.ps1 (or .venv\Scripts\Activate.ps1 from tools\python)
lbm mrt gen-code d3q19
```

More detailed info can be obtained by running:

```
<command> --help
```
for instance `lbm mrt gen-code --help` to see available lattices and extra options of the command.

## Design notes

- **Memory layout**: populations fields are currently stored array-of-structs (AoS), indexed node-major. This was the simplest layout to reason about while the solver, equilibria, and boundary conditions were still being designed and validated. A structure-of-arrays (SoA) layout is a known, deliberate open question: it should help the streaming step (contiguous per-direction access) and could help or hurt the collision step depending on the velocity set size, but hasn't been measured yet.

## Roadmap

### Performance

- [ ] Structure-of-arrays (SoA) memory layout, benchmarked against the current AoS layout.
- [ ] GPU backend, once SoA is in place.

### Collision operators

- [ ] MRT (the matrices used during early prototyping assumed a different population ordering than the procedural, by-pairs one used today; re-deriving them against the current velocity sets is now automated by a Python tool in `tools/python/lbm/mrt`, so only the C++ operator itself remains to be written).
- [ ] Problem-specific operators for particular equations (e.g. solving the Poisson equation).

### Equilibria

- [ ] Linear and cubic equilibrium policies (e.g. for transport-type problems).

### Velocity sets

- [ ] Multispeed velocity sets.

### Boundary conditions

- [ ] Mei-style interpolated/curved boundary conditions - would let Hagen-Poiseuille run against an actual curved pipe wall instead of a staircase approximation.
- [ ] Zou-He inlet/outlet bcs for Dirichlet-type boundary conditions.
- [ ] Specular reflection bounceback, to allow free-slip imposition.

### Solver / physics

- [ ] Multiphase.
- [ ] Coupled multiphysics: thermal-fluid, and fluid-circuit or fluid-thermo-electric coupling.
- [ ] Physical-Lattice units converter.

### Simulations

- [ ] A Poisson-equation solve case, once a dedicated collision operator exists for it.
- [ ] A simple porous-medium case.

### Input-Output

- [ ] Timestamp for results.
- [ ] csv output for convergence rates.
- [ ] json file with run setup.

## License

See LICENSE.
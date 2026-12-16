// Obstructed 3D Duct Flow - Octahedron Obstacle - Steady State Run - Medium Re

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/obstructed_duct_runs.hpp>

int main () {
    using VS = lbm::velocity::D3Q27;
    sim::app::runObstructedDuctL1ForwardSteadyState<VS>(sim::app::obstructed_duct_medium_re_physics<VS::D>);
    return 0;
}

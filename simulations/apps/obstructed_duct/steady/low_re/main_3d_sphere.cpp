// Obstructed 3D Duct Flow - Sphere Obstacle - Steady State Run - Low Re

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/obstructed_duct_runs.hpp>

int main () {
    using VS = lbm::velocity::D3Q27;
    sim::app::runObstructedDuctL2ForwardSteadyState<VS>(sim::app::obstructed_duct_low_re_physics<VS::D>);
    return 0;
}

// Obstructed 3D Duct Flow - Cube Obstacle - Steady State Run 

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/obstructed_duct_runs.hpp>

int main () {
    using VS = lbm::velocity::D3Q27;
    sim::app::runObstructedDuctLInfForwardSteadyState<VS>();
    return 0;
}

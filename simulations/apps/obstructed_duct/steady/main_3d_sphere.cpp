// Obstructed 3D Duct Flow - Sphere Obstacle - Steady State Run 

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/obstructed_duct_runs.hpp>

int main () {
    using VS = lbm::velocity::D3Q27;
    sim::app::runObstructedDuctL2ForwardSteadyState<VS>();
    return 0;
}

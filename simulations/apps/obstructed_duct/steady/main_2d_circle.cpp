// Obstructed 2D Duct Flow - Circle Obstacle - Steady State Run

#include <lbm/velocity/sets/sets_2d.hpp>
#include <sim/app/obstructed_duct_runs.hpp>

int main () {
    using VS = lbm::velocity::D2Q9;
    sim::app::runObstructedDuctL2ForwardSteadyState<VS>();
    return 0;
}

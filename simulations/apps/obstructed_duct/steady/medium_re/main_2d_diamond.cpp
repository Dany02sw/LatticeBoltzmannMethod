// Obstructed 2D Duct Flow - Diamond Obstacle - Steady State Run - Medium Re

#include <lbm/velocity/sets/sets_2d.hpp>
#include <sim/app/obstructed_duct_runs.hpp>

int main () {
    using VS = lbm::velocity::D2Q9;
    sim::app::runObstructedDuctL1ForwardSteadyState<VS>(sim::app::obstructed_duct_medium_re_physics<VS::D>);
    return 0;
}

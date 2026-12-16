// Obstructed 2D Duct Flow - Square Obstacle - Steady State Run - Low Re

#include <lbm/velocity/sets/sets_2d.hpp>
#include <sim/app/obstructed_duct_runs.hpp>

int main () {
    using VS = lbm::velocity::D2Q9;
    sim::app::runObstructedDuctLInfForwardSteadyState<VS>(sim::app::obstructed_duct_low_re_physics<VS::D>);
    return 0;
}

// Obstructed 2D Duct Flow - Square Obstacle - Unsteady Run  

#include <lbm/velocity/sets/sets_2d.hpp>
#include <sim/app/obstructed_duct_runs.hpp>

int main () {
    using VS = lbm::velocity::D2Q9;
    sim::app::runObstructedDuctLInfForwardUnsteady<VS>();
    return 0;
}

// Taylor-Green Vortex 2D Decay

#include <lbm/velocity/sets/sets_2d.hpp>
#include <sim/app/taylor_green_vortex_runs.hpp>

int main () {
    using VS = lbm::velocity::D2Q9;
    sim::app::runTaylorGreenVortexTests<VS>();
    sim::app::runTaylorGreenVortexForward<VS>();
    return 0;
}

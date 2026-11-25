// Lid Cavity 2D flow - full suite

#include <lbm/velocity/sets/sets_2d.hpp>
#include <sim/app/lid_cavity_runs.hpp>

int main() {
    using VS = lbm::velocity::D2Q9;
    sim::app::runLidCavitySuite<VS>();
    return 0;
}
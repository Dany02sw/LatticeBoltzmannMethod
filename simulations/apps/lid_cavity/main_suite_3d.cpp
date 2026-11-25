// Lid Cavity 3D flow - full suite

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/lid_cavity_runs.hpp>

int main() {
    using VS = lbm::velocity::D3Q27;
    sim::app::runLidCavitySuite<VS>();
    return 0;
}
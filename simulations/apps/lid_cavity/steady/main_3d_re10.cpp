// Lid Cavity 3D flow - Re10

#include <lbm/velocity/sets/sets_3d.hpp>

#include <sim/app/lid_cavity_runs.hpp>

int main() {
    using VS = lbm::velocity::D3Q27;
    sim::app::runLidCavityForward<VS>(sim::app::LidCavityCase::Re10);
    return 0;
}
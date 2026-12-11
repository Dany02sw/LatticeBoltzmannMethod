// Lid Cavity 2D flow - Re1000

#include <lbm/velocity/sets/sets_2d.hpp>

#include <sim/app/lid_cavity_runs.hpp>

int main() {
    using VS = lbm::velocity::D2Q9;
    sim::app::runLidCavityForward<VS>(sim::app::LidCavityCase::Re1000);
    return 0;
}
// Mixed Couette Poiseuille 3D Flow

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/mixed_couette_poiseuille_runs.hpp>

int main () {
    using VS = lbm::velocity::D3Q15;
    sim::app::runMixedCouettePoiseuilleTests<VS>();
    sim::app::runMixedCouettePoiseuilleForward<VS>();
    return 0;
}

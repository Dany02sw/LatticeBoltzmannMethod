// Mixed Couette Poiseuille 3D Flow - Pure Couette

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/mixed_couette_poiseuille_runs.hpp>

int main () {
    using VS = lbm::velocity::D3Q15;
    sim::app::runMixedCouettePoiseuilleDefaultEntry<VS, sim::app::MixedCouettePoiseuilleCase::PureCouette>();
    return 0;
}

// Mixed Couette Poiseuille 2D Flow - Three Quarter Poiseuille

#include <lbm/velocity/sets/sets_2d.hpp>
#include <sim/app/mixed_couette_poiseuille_runs.hpp>

int main () {
    using VS = lbm::velocity::D2Q9;
    sim::app::runMixedCouettePoiseuilleDefaultEntry<VS, sim::app::MixedCouettePoiseuilleCase::ThreeQuarterPoiseuille>();
    return 0;
}

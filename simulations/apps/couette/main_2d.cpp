// Couette 2D Flow

#include <lbm/velocity/sets/sets_2d.hpp>
#include <sim/app/couette_runs.hpp>

int main () {
    using VS = lbm::velocity::D2Q9;
    sim::app::runCouetteTests<VS>();
    sim::app::runCouetteForward<VS>();
    return 0;
}

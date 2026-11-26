// Couette 3D Flow

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/couette_runs.hpp>

int main () {
    using VS = lbm::velocity::D3Q15;
    sim::app::runCouetteTests<VS>();
    sim::app::runCouetteForward<VS>();
    return 0;
}

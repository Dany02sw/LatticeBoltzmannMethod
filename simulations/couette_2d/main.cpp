// Couette 2D Flow

#include <lbm/velocity/sets/sets_2d.hpp>
#include <sim/app/couette_convergence_test.hpp>

int main () {
    using VS = lbm::velocity::D2Q9;
    sim::app::runCouetteMain<VS>();
    return 0;
}

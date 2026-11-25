// Plane-Poiseuille 2D Flow

#include <lbm/velocity/sets/sets_2d.hpp>
#include <sim/app/plane_poiseuille_runs.hpp>

int main () {
    using VS = lbm::velocity::D2Q9;
    sim::app::runPlanePoiseuilleTests<VS>();
    sim::app::runPlanePoiseuilleForward<VS>();
    return 0;
}

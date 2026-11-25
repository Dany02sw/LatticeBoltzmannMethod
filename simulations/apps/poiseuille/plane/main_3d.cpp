// Plane-Poiseuille 3D Flow

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/plane_poiseuille_runs.hpp>

int main () {
    using VS = lbm::velocity::D3Q19;
    sim::app::runPlanePoiseuilleTests<VS>();
    sim::app::runPlanePoiseuilleForward<VS>();
    return 0;
}

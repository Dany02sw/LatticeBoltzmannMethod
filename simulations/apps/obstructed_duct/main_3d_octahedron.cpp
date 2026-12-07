// Obstructed 3D Duct Flow - Octahedron Obstacle  

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/obstructed_duct_runs.hpp>

int main () {
    using VS = lbm::velocity::D3Q27;
    sim::app::runObstructedDuctL1Forward<VS>();
    return 0;
}

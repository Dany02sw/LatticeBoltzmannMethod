// Taylor-Green Vortex 3D Decay

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/taylor_green_vortex_3d_benchmark.hpp>

int main () {
    using VS = lbm::velocity::D3Q27;
    sim::app::runTaylorGreenVortex3DBenchmark<VS>();
    return 0;
}

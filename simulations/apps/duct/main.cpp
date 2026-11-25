// Duct Flow

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/duct_runs.hpp>

int main () {
    using VS = lbm::velocity::D3Q19;
    sim::app::runDuctTests<VS>();
    sim::app::runDuctForward<VS>();
    return 0;
}

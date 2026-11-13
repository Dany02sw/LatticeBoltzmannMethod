// Plane-Poiseuille 3D Flow

#include <cstddef>

#include <lbm/velocity/sets/sets_3d.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>

#include <sim/domain/channel/poiseuille.hpp>
#include <sim/forcing/poiseuille.hpp>
#include <sim/exact/plane_poiseuille.hpp>
#include <sim/validation/sweep.hpp>

namespace {

    using VS = lbm::velocity::D3Q19;
    using L  = lbm::grid::CartesianLayout<VS::D>;

} // namespace

int main() {
    constexpr std::size_t WallAxisIdx = 1;
}
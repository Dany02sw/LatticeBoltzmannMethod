// Regression test for lbm/postprocess/io/vtk_export.hpp: the same physical field, stored once
// through a CartesianLayout and once through a BlockLayout covering the same global grid, must
// produce byte-identical gathered output. This is what actually matters: whichever axis/component
// convention is picked, CartesianLayout and BlockLayout must agree once gathered.
#include <array>
#include <cstddef>
#include <iostream>

#include <lbm/types.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>
#include <lbm/grid/layout/block_layout.hpp>
#include <lbm/postprocess/io/vtk_export.hpp>

using namespace lbm;
using lbm::grid::BlockLayout;
using lbm::grid::CartesianLayout;

namespace {

    constexpr Dim D = 3;
    constexpr std::size_t nx = 4, ny = 3, nz = 2; // deliberately distinct sizes on every axis

    [[nodiscard]] Real densityAt(const Coords<D>& c) {
        return Real(c[0] * 100 + c[1] * 10 + c[2]); // unique per point, easy to decode by hand
    }

    [[nodiscard]] Field<D> velocityAt(const Coords<D>& c) {
        return {Real(c[0]), Real(c[1]) * 10, Real(c[2]) * 100}; // components on very different scales
    }

} // namespace

int main() {
    const CartesianLayout<D> cart{Coords<D>{Coord(nx), Coord(ny), Coord(nz)}};
    const BlockLayout<D>     block{Coords<D>{2, 1, 2}, Coords<D>{2, 3, 1}}; // 2x1x2 blocks of 2x3x1 -> same 4x3x2 global grid

    if (cart.gridVolume() != block.gridVolume()) {
        std::cerr << "FAIL: cart and block grid volumes differ\n";
        return 1;
    }

    GridBuffer<Real>     rho_cart(cart.gridVolume()),  rho_block(block.gridVolume());
    GridBuffer<Field<D>> vel_cart(cart.gridVolume()),  vel_block(block.gridVolume());

    for (Coord x = 0; x < Coord(nx); ++x)
        for (Coord y = 0; y < Coord(ny); ++y)
            for (Coord z = 0; z < Coord(nz); ++z) {
                const Coords<D> c{x, y, z};
                rho_cart[cart.nodeIndex(c)]   = densityAt(c);
                rho_block[block.nodeIndex(c)] = densityAt(c);
                vel_cart[cart.nodeIndex(c)]   = velocityAt(c);
                vel_block[block.nodeIndex(c)] = velocityAt(c);
            }

    GridBuffer<Real>     rho_scratch_cart, rho_scratch_block;
    GridBuffer<Field<D>> vel_scratch_cart, vel_scratch_block;

    // The views themselves aren't needed here: this test only checks the scratch buffers they
    // were built from, so the result (which also validates field.num_points downstream) is discarded.
    [[maybe_unused]] auto rho_view_cart  = lbm::postprocess::gatherScalarField<D>("rho", cart,  rho_cart,  rho_scratch_cart);
    [[maybe_unused]] auto rho_view_block = lbm::postprocess::gatherScalarField<D>("rho", block, rho_block, rho_scratch_block);
    [[maybe_unused]] auto vel_view_cart  = lbm::postprocess::gatherVectorField<D>("vel", cart,  vel_cart,  vel_scratch_cart);
    [[maybe_unused]] auto vel_view_block = lbm::postprocess::gatherVectorField<D>("vel", block, vel_block, vel_scratch_block);

    bool ok = true;
    for (std::size_t i = 0; i < rho_scratch_cart.size(); ++i)
        if (rho_scratch_cart[i] != rho_scratch_block[i]) {
            std::cerr << "FAIL: rho mismatch at gathered index " << i << "\n";
            ok = false;
        }
    for (std::size_t i = 0; i < vel_scratch_cart.size(); ++i)
        if (vel_scratch_cart[i] != vel_scratch_block[i]) {
            std::cerr << "FAIL: vel mismatch at gathered index " << i << "\n";
            ok = false;
        }

    const auto points = lbm::postprocess::vtkPoints<D>(cart);
    if (points[0] != nz || points[1] != ny || points[2] != nx) {
        std::cerr << "FAIL: vtkPoints axis order\n";
        ok = false;
    }

    std::cout << (ok ? "OK: CartesianLayout and BlockLayout agree after gathering.\n"
                      : "FAILED: see messages above.\n");
    return ok ? 0 : 1;
}
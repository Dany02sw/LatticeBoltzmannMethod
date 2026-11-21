#pragma once

#include <array>
#include <cassert>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>
#include <lbm/grid/fields/macro_state_buffer.hpp>

#include <tbx/io/output/field_view.hpp>

namespace lbm::postprocess {

    // VTK's ImageData expects the first extent axis to vary fastest in the flattened buffers.
    // CartesianLayout::nodeIndex makes the LAST coordinate vary fastest, so the geometry axes are
    // declared reversed here (points[0] = size along coords[D-1], ...) to match that order: for a
    // CartesianLayout, gatherScalarField/gatherVectorField below then degenerate into a straight,
    // contiguous copy. BlockLayout's memory order never lines up with a single global axis either
    // way, so it needs the same reorder regardless of which convention is chosen; this one is free
    // for the common case (CartesianLayout) and costs nothing extra for BlockLayout.
    template <Dim D, grid::Layout<D> L>
    [[nodiscard]] std::array<std::size_t, D> vtkPoints(const L& layout) noexcept {
        const Coords<D>& sizes = layout.sizes();
        std::array<std::size_t, D> points;
        for (Dim d = 0; d < D; ++d)
            points[d] = std::size_t(sizes[D - 1 - d]);
        return points;
    }

    template <Dim D>
    [[nodiscard]] std::array<Real, D> uniformSpacing(Real dx = Real(1)) noexcept {
        std::array<Real, D> spacing;
        spacing.fill(dx);
        return spacing;
    }


    // Gathers a scalar GridBuffer into VTK's canonical point order (see vtkPoints). scratch is
    // owned by the caller and meant to be reused across frames: a time series pays one resize
    // (a no-op once the buffer has already grown to grid size), never a fresh allocation.
    template <Dim D, grid::Layout<D> L>
    [[nodiscard]] tbx::io::FieldView<Real> gatherScalarField(
        std::string name, const L& layout,
        const GridBuffer<Real>& source, GridBuffer<Real>& scratch
    ) {
        assert(source.size() == std::size_t(layout.gridVolume()) && "gatherScalarField: source size does not match the layout");

        const grid::CartesianLayout<D> canonical{layout.sizes()};
        scratch.resize(layout.gridVolume());
        for (Index out_idx = 0; out_idx < layout.gridVolume(); ++out_idx)
            scratch[out_idx] = source[layout.nodeIndex(canonical.idxToCoords(out_idx))];

        return tbx::io::makeScalarField(std::move(name), scratch);
    }

    // Same gather as above, plus a component reversal (component c <-> D-1-c) so that a vector's
    // components line up with the reversed geometry axes from vtkPoints. For a CartesianLayout this
    // reversal is the only real cost left: the point gather itself is already a straight copy.
    template <Dim D, grid::Layout<D> L>
    [[nodiscard]] tbx::io::FieldView<Real> gatherVectorField(
        std::string name, const L& layout,
        const GridBuffer<Field<D>>& source, GridBuffer<Field<D>>& scratch
    ) {
        assert(source.size() == std::size_t(layout.gridVolume()) && "gatherVectorField: source size does not match the layout");

        const grid::CartesianLayout<D> canonical{layout.sizes()};
        scratch.resize(layout.gridVolume());
        for (Index out_idx = 0; out_idx < layout.gridVolume(); ++out_idx) {
            const Field<D>& v = source[layout.nodeIndex(canonical.idxToCoords(out_idx))];
            for (Dim c = 0; c < D; ++c)
                scratch[out_idx][D - 1 - c] = v[c];
        }

        return tbx::io::makeVectorField<Real, D>(std::move(name), scratch);
    }


    // Convenience over the two fields a MacroStateBuffer actually exposes for export (density and
    // the current velocity, not velocityFieldOld, which is an internal convergence artifact rather
    // than something worth visualizing). rho_scratch/vel_scratch follow the same reuse-across-frames
    // rule as the scratch buffers above.
    template <Dim D, grid::Layout<D> L>
    [[nodiscard]] std::vector<tbx::io::FieldView<Real>> gatherMacroStateFields(
        const L& layout, const grid::MacroStateBuffer<D>& macro,
        GridBuffer<Real>& rho_scratch, GridBuffer<Field<D>>& vel_scratch
    ) {
        return {
            gatherScalarField<D>("density",  layout, macro.densityField(),  rho_scratch),
            gatherVectorField<D>("velocity", layout, macro.velocityField(), vel_scratch)
        };
    }

} // namespace lbm::postprocess
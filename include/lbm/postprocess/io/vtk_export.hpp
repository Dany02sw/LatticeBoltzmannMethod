#pragma once

#include <array>
#include <cassert>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include <tbx/io/output/field_view.hpp>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/fields/macro_state_buffer.hpp>


namespace lbm::postprocess {

    template <Dim D, grid::Layout<D> L>
    [[nodiscard]] std::array<std::size_t, D> vtkPoints(const L& layout) noexcept {
        const Coords<D>& sizes = layout.sizes();
        std::array<std::size_t, D> points;
        for (Dim d = 0; d < D; ++d)
            points[d] = std::size_t(sizes[d]);
        return points;
    }

    namespace detail {

        // Decomposes a flat VTK point index into grid coords, axis 0 varying fastest
        // (VTK ImageData convention), independently of how the layout orders them in memory.
        template <Dim D>
        [[nodiscard]] Coords<D> vtkIdxToCoords(Index idx, const Coords<D>& sizes) noexcept {
            Coords<D> coords;
            for (Dim d = 0; d < D; ++d) {
                coords[d] = idx % sizes[d];
                idx      /= sizes[d];
            }
            return coords;
        }

    } // namespace detail
    

    template <Dim D>
    [[nodiscard]] std::array<Real, D> uniformSpacing(Real dx = Real(1)) noexcept {
        std::array<Real, D> spacing;
        spacing.fill(dx);
        return spacing;
    }


    // Gathers a scalar GridBuffer into VTK's point order (see vtkPoints). Generally a real
    // transpose now, not a straight copy (negligible next to the solver's cost). scratch is
    // owned by the caller and reused across frames, so a time series pays one resize, not
    // one allocation per frame.
    template <Dim D, grid::Layout<D> L>
    [[nodiscard]] tbx::io::FieldView<Real> gatherScalarField(
        std::string name, const L& layout,
        const GridBuffer<Real>& source, GridBuffer<Real>& scratch
    ) {
        assert(source.size() == std::size_t(layout.gridVolume()) && "gatherScalarField: source size does not match the layout");

        const Coords<D>& sizes = layout.sizes();
        scratch.resize(layout.gridVolume());
        for (Index out_idx = 0; out_idx < layout.gridVolume(); ++out_idx)
            scratch[out_idx] = source[layout.nodeIndex(detail::vtkIdxToCoords<D>(out_idx, sizes))];

        return tbx::io::makeScalarField(std::move(name), scratch);
    }

    // Same gather; components stay in coords order (vx/vy/vz line up with VTK axes 0/1/2).
    template <Dim D, grid::Layout<D> L>
    [[nodiscard]] tbx::io::FieldView<Real> gatherVectorField(
        std::string name, const L& layout,
        const GridBuffer<Field<D>>& source, GridBuffer<Field<D>>& scratch
    ) {
        assert(source.size() == std::size_t(layout.gridVolume()) && "gatherVectorField: source size does not match the layout");

        const Coords<D>& sizes = layout.sizes();
        scratch.resize(layout.gridVolume());
        for (Index out_idx = 0; out_idx < layout.gridVolume(); ++out_idx)
            scratch[out_idx] = source[layout.nodeIndex(detail::vtkIdxToCoords<D>(out_idx, sizes))];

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
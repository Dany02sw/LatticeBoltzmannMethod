#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/detail/helpers/cartesian_index.hpp>
#include <lbm/grid/detail/helpers/cartesian_coords.hpp>

namespace lbm::grid::detail {

    template <Dim D>
    class CartesianShape {
        public:
            explicit CartesianShape(Coords<D> sizes) : sizes_{sizes} {}

            [[nodiscard]] Index     nodeIndex(const Coords<D>& coords) const noexcept { return cartesianIndex<D>(coords, sizes_); }
            [[nodiscard]] Coords<D> idxToCoords(const Index idx)       const noexcept { return cartesianCoords<D>(idx, sizes_); }
            
            [[nodiscard]] const Coords<D>& sizes() const noexcept { return sizes_; }

        private:
            Coords<D> sizes_;
    };

} // namespace lbm::grid::detail
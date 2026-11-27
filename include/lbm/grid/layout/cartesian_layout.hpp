#pragma once

#include <tbx/linalg/operators/reduction.hpp>
#include <tbx/linalg/operators/binary/product_op.hpp>

#include <lbm/types.hpp>

namespace lbm::grid {

    template <Dim D>
    class CartesianLayout {
        public:
            explicit CartesianLayout(Coords<D> sizes) noexcept :
                sizes_{std::move(sizes)},
                grid_volume_{tbx::linalg::reduction<tbx::linalg::ProductOp>(sizes_)} {}


            [[nodiscard]] Index nodeIndex(const Coords<D>& coords) const noexcept {
                Index idx = coords[0];
                for (Dim d = 1; d < D; ++d)
                    idx = idx * sizes_[d] + coords[d];
                return idx;
            }

            [[nodiscard]] Coords<D> idxToCoords(Index idx) const noexcept {
                Coords<D> c;
                for (DimIndex d = D - 1; d >= 0; --d) {
                    c[d] = idx % sizes_[d];
                    idx /= sizes_[d];
                }
                return c;
            }

            
            [[nodiscard]] const Coords<D>& sizes()      const noexcept { return sizes_; }
            [[nodiscard]]       GridVolume gridVolume() const noexcept { return grid_volume_; }

        private:
            const Coords<D>  sizes_;
            const GridVolume grid_volume_;

    };

} // namespace lbm::grid
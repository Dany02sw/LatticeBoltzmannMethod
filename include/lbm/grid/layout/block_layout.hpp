#pragma once

#include <utility>

#include <tbx/linalg/operators/elementwise/sum.hpp>
#include <tbx/linalg/operators/elementwise/product.hpp>

#include <lbm/types.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>


namespace lbm::grid {

    template <Dim D>
    class BlockLayout {
        public:
            explicit BlockLayout(Coords<D> blocks, Coords<D> block_sizes) noexcept :
                blocks_layout_{std::move(blocks)},
                local_layout_{std::move(block_sizes)},
                sizes_{computeSizes(blocks_layout_, local_layout_)},
                grid_volume_{blocks_layout_.gridVolume() * local_layout_.gridVolume()} {}

            [[nodiscard]] Index nodeIndex(const Coords<D>& coords) const noexcept {
                const Coords<D>& local_sizes = local_layout_.sizes();
                Coords<D>        block_coords;
                Coords<D>        local_coords;

                for (Dim d = 0; d < D; ++d) {
                    block_coords[d] = coords[d] / local_sizes[d];
                    local_coords[d] = coords[d] % local_sizes[d];
                }

                const Index block_idx = blocks_layout_.nodeIndex(block_coords);
                const Index local_idx = local_layout_.nodeIndex(local_coords);
                return block_idx * local_layout_.gridVolume() + local_idx;
            }

            [[nodiscard]] Coords<D> idxToCoords(Index idx) const noexcept {
                const GridVolume local_volume = local_layout_.gridVolume();
                const Index      block_idx    = idx / local_volume;
                const Index      local_idx    = idx % local_volume;

                const Coords<D> block_coords = blocks_layout_.idxToCoords(block_idx);
                const Coords<D> local_coords = local_layout_.idxToCoords(local_idx);

                using tbx::linalg::operator+;
                using tbx::linalg::operator*;
                return block_coords * local_layout_.sizes() + local_coords;
            }
            
            [[nodiscard]] const Coords<D>& sizes()      const noexcept { return sizes_; }
            [[nodiscard]]       GridVolume gridVolume() const noexcept { return grid_volume_; }

        private:
            const CartesianLayout<D> blocks_layout_;
            const CartesianLayout<D> local_layout_;
            const Coords<D>          sizes_;
            const GridVolume         grid_volume_;


            [[nodiscard]] static constexpr Coords<D> computeSizes(
                const CartesianLayout<D>& blocks_layout,
                const CartesianLayout<D>& local_layout
            ) noexcept {
                using tbx::linalg::operator*;
                return blocks_layout.sizes() * local_layout.sizes();
            }

    };

} // namespace lbm::grid
#pragma once

#include <vector>

#include <lbm/types.hpp>
#include <lbm/grid/detail/buffers/grid_buffer.hpp>

namespace lbm::grid::detail {
    
    template <LatticeSize Q>
    class PartitionedGridBuffer : public detail::GridBuffer {
        public:
            explicit PartitionedGridBuffer(BufferSize buffer_size) : 
                detail::GridBuffer(buffer_size){}

            [[nodiscard]] Real  f(Index node_idx, PopIndex q) const noexcept { return this->f_[flatIndex(node_idx, q)]; }
            [[nodiscard]] Real& f(Index node_idx, PopIndex q)       noexcept { return this->f_[flatIndex(node_idx, q)]; }

            [[nodiscard]] Real& f_new(Index node_idx, PopIndex q)   noexcept { return this->f_new_[flatIndex(node_idx, q)]; }

            [[nodiscard]] const std::vector<Index>& fluidNodes() const noexcept { return fluid_nodes; }

        protected:
            std::vector<Index> fluid_nodes;
            // std::vector<int> solid_nodes;
            // std::vector<int> interface_nodes;

        private:
            [[nodiscard]] static constexpr Index flatIndex(Index node_idx, PopIndex q) noexcept {
                return node_idx*Q + q;
            }
            
    };
} // namespace lbm::grid::detail
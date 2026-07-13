#pragma once

#include <grids/detail/grid_buffer.hpp>

namespace lbm::grid {
    
    template <int Q>
    class PartitionedGridBuffer : public GridBuffer{

        public:
            explicit PartitionedGridBuffer(int buffer_size, int grid_size) : 
                GridBuffer(buffer_size){
                    fluid_nodes.reserve(grid_size);
                    for(int idx = 0; idx < grid_size; ++idx)
                        fluid_nodes.push_back(idx);
                }

            double  f(int node_idx, int q) const { return this->f_[flatIndex(node_idx, q)]; }
            double& f(int node_idx, int q)       { return this->f_[flatIndex(node_idx, q)]; }

            double& f_new(int node_idx, int q)   { return this->f_new_[flatIndex(node_idx, q)]; }

            const std::vector<int>& fluidNodes()     const { return fluid_nodes; }

        protected:
            std::vector<int> fluid_nodes;
            // std::vector<int> solid_nodes;
            // std::vector<int> interface_nodes;

            void rebuildIndexList() { /*TODO: loop sugli ostacoli che rimuove i nodi solidi*/ }

        private:
            int flatIndex(int node_idx, int q) const { return node_idx*Q + q; }
    };
} // namespace lbm::grid
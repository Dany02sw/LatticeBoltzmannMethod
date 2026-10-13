#pragma once

// #include <lbm/grid/models/cartesian_grid/cartesian_grid_1d.hpp>
// #include <lbm/grid/models/cartesian_grid/cartesian_grid_2d.hpp>
// #include <lbm/grid/models/cartesian_grid/cartesian_grid_3d.hpp>


#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

#include <lbm/grid/detail/buffers/partitioned_grid_buffer.hpp>
#include <lbm/grid/detail/buffers/macro_state_buffer.hpp>

#include <lbm/grid/detail/helpers/compute_fluid_nodes.hpp>
#include <lbm/grid/detail/helpers/cartesian_shape.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::grid {

    template <velocity::VelocitySet VS>
    class CartesianGrid :
        public detail::PartitionedGridBuffer<VS::Q>,
        public detail::MacroStateBuffer<VS::D>{
            public:
                static constexpr Dim         D = VS::D;
                static constexpr LatticeSize Q = VS::Q; 

                explicit CartesianGrid(Coords<D> sizes, GridSize) :
                    detail::PartitionedGridBuffer<Q>(nx*ny*nz*Q),
                    detail::MacroStateBuffer<VS::D>(nx*ny*nz),
                    nx_{nx}, ny_{ny}, nz_{nz} {
                        rebuildIndexList();
                    }

                void rebuildIndexList() { this->fluid_nodes = detail::computeFluidNodes(*this); }

            private:
                const detail::CartesianShape<D> cartesian_shape;
    };

} // namespace lbm::grid
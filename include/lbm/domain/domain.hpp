#pragma once

#include <utility>
#include <concepts>

#include <lbm/velocity/concepts.hpp>

#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/dynamic_domain_bcs.hpp>
#include <lbm/bcs/default_static_domain_bcs.hpp>
#include <lbm/bcs/solid_regions.hpp>

#include <lbm/grid/concepts.hpp>
#include <lbm/grid/boundary_resolver_concept.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/grid/grid_topology.hpp>


namespace lbm::domain {

    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, bcs::DynamicBC DynBCs = bcs::NoDynamicDomainBCs<VS::D>>
    class Domain {
        public:
            explicit Domain(const Domain&) = delete;
            explicit Domain(Domain&&)      = delete;


            template <
                grid::BoundaryResolver<VS, L> BR = bcs::DefaultStaticDomainBCs<VS, L>,
                bcs::Solid                    S  = bcs::NoSolidRegions<VS::D>
            > 
            explicit Domain(grid::Grid<VS, L> grid, BR boundary_resolver = BR{}, DynBCs dynamic_bcs = DynBCs{}, S solid = S{}) :
                grid_{std::move(grid)}, dynamic_bcs_{std::move(dynamic_bcs)},
                topology_{grid::computeGridTopology<VS>(grid_.layout(), solid.nodes(), boundary_resolver)} {}


            template <
                std::invocable<grid::Grid<VS, L>&> MakeDynBCs,
                grid::BoundaryResolver<VS, L>      BR = bcs::DefaultStaticDomainBCs<VS, L>,
                bcs::Solid                         S  = bcs::NoSolidRegions<VS::D>
            >
                requires std::same_as<std::invoke_result_t<MakeDynBCs, grid::Grid<VS, L>&>, DynBCs>
            explicit Domain(grid::Grid<VS, L> grid, MakeDynBCs make_dynamic_bcs, BR boundary_resolver = BR{}, S  solid = S{}) :
                grid_{std::move(grid)}, dynamic_bcs_{make_dynamic_bcs(grid_)},
                topology_{grid::computeGridTopology<VS>(grid_.layout(), solid.nodes(), boundary_resolver)} {}

            
            [[nodiscard]] const grid::Grid<VS, L>& grid() const noexcept { return grid_; }
            [[nodiscard]]       grid::Grid<VS, L>& grid()       noexcept { return grid_; }

            void applyDynamicBcs() const noexcept { dynamic_bcs_.apply(); }

            [[nodiscard]] const grid::GridTopology& topology() const noexcept { return topology_; }


        private:
            grid::Grid<VS, L> grid_;
            DynBCs dynamic_bcs_;
            const grid::GridTopology topology_;

    };

} // namespace lbm::domain
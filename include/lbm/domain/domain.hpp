#pragma once

#include <utility>
#include <concepts>
#include <type_traits>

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

    namespace detail {
    
        template <typename DynBCs, Dim D>
        concept TrivialDynamicBCs = std::same_as<DynBCs, bcs::NoDynamicDomainBCs<D>>;

        template <typename F, typename VS, typename L, typename DynBCs>
        concept DynamicBCsFactory = 
            velocity::VelocitySet<VS>             &&
            grid::Layout<L, VS::D>                &&
            std::invocable<F, grid::Grid<VS, L>&> &&
            std::same_as<std::invoke_result_t<F, grid::Grid<VS, L>&>, DynBCs>;
    
    } // namespace detail


    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, bcs::DynamicBC DynBCs = bcs::NoDynamicDomainBCs<VS::D>>
    class Domain {
        public:
            Domain(const Domain&) = delete;
            Domain(Domain&&)      = delete;


            template <
                grid::BoundaryResolver<VS, L> BR = bcs::DefaultStaticDomainBCs<VS, L>,
                bcs::Solid                    S  = bcs::NoSolidRegions<VS::D>
            > 
                requires detail::TrivialDynamicBCs<DynBCs, VS::D>
            explicit Domain(grid::Grid<VS, L> grid, BR boundary_resolver = BR{}, S solid = S{}) :
                Domain{std::move(grid), [](grid::Grid<VS, L>&) { return DynBCs{}; }, std::move(boundary_resolver), std::move(solid)} {}


            template <
                detail::DynamicBCsFactory<VS, L, DynBCs> MakeDynBCs,
                grid::BoundaryResolver<VS, L>            BR = bcs::DefaultStaticDomainBCs<VS, L>,
                bcs::Solid                               S  = bcs::NoSolidRegions<VS::D>
            > 
            explicit Domain(grid::Grid<VS, L> grid, MakeDynBCs make_dynamic_bcs, BR boundary_resolver = BR{}, S  solid = S{}) :
                grid_{std::move(grid)}, dynamic_bcs_{make_dynamic_bcs(grid_)},
                topology_{grid::computeGridTopology<VS>(grid_.layout(), solid.nodes(), boundary_resolver)} {}


            [[nodiscard]] decltype(auto) populations() const noexcept { return grid_.populations(); }
            [[nodiscard]] decltype(auto) populations()       noexcept { return grid_.populations(); }

            [[nodiscard]] decltype(auto) macroState() const noexcept { return grid_.macroState(); }
            [[nodiscard]] decltype(auto) macroState()       noexcept { return grid_.macroState(); }

            [[nodiscard]] decltype(auto) layout() const noexcept { return grid_.layout(); }

            void applyDynamicBcs() const noexcept { dynamic_bcs_.apply(); }

            [[nodiscard]] const grid::GridTopology& topology() const noexcept { return topology_; }

            [[nodiscard]] BufferSize nFluidNodes()         const noexcept { return topology().fluid_nodes.size(); }
            [[nodiscard]] BufferSize computationalVolume() const noexcept { return nFluidNodes() * VS::Q;         }


        private:
            grid::Grid<VS, L> grid_;
            DynBCs dynamic_bcs_;
            const grid::GridTopology topology_;

    };

    
    template <
        velocity::VelocitySet VS, grid::Layout<VS::D> L,
        std::invocable<grid::Grid<VS, L>&> MakeDynBCs,
        grid::BoundaryResolver<VS, L> BR = bcs::DefaultStaticDomainBCs<VS, L>,
        bcs::Solid                    S  = bcs::NoSolidRegions<VS::D>
    > 
    Domain(grid::Grid<VS, L>, MakeDynBCs, BR = BR{}, S = S{})
        -> Domain<VS, L, std::invoke_result_t<MakeDynBCs, grid::Grid<VS, L>&>>;

} // namespace lbm::domain
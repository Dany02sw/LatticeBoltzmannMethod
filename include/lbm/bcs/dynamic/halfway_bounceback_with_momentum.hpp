#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

#include <lbm/bcs/detail/concepts.hpp>
#include <lbm/bcs/dynamic/detail/wall_link.hpp>
#include <lbm/bcs/dynamic/detail/wall_correction.hpp>
#include <lbm/bcs/dynamic/detail/collect_bounceback_links.hpp>

#include <lbm/grid/streaming_link.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/grid/fields/populations_buffer.hpp>
#include <lbm/grid/fields/macro_state_buffer.hpp>
#include <lbm/grid/concepts.hpp>


namespace lbm::bcs {

    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, grid::GridPhysVectorField<VS::D> UWall>
    class HalfwayBouncebackWithMomentum {
        public:
            static constexpr Dim D = VS::D;

            template <detail::MaskPredicate<D> Predicate>
            explicit HalfwayBouncebackWithMomentum(grid::Grid<VS, L>& grid, UWall u_wall, Predicate owns_raw_target) :
                populations_{grid.populations()},
                macro_state_{grid.macroState()},
                u_wall_{std::move(u_wall)},
                links_{detail::collectBouncebackLinks<VS>(grid.layout(), owns_raw_target)} {}

            void apply() const noexcept {
                for (const detail::WallLink<D>& link : links_) {
                    const Real f_incident      = populations_.f(link.indices.source.idx, link.indices.source.q);
                    const Real wall_correction = detail::wallCorrection<VS>(macro_state_, link, u_wall_);
                    populations_.f_new(link.indices.target.idx, link.indices.target.q) = f_incident + wall_correction;
                }    
            }

            
        private:
            grid::PopulationsBuffer<VS::Q>& populations_;
            const grid::MacroStateBuffer<VS::D>& macro_state_;
            const UWall u_wall_;
            const std::vector<detail::WallLink<D>> links_;
        
    };

} // namespace lbm::bcs
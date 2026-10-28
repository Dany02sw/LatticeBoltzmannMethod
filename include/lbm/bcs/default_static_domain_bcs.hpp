#pragma once

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <lbm/bcs/detail/everywhere.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>

namespace lbm::bcs {

    template <velocity::VelocitySet VS, grid::Layout<VS::D> L>
    using DefaultStaticDomainBCs = StaticDomainBCs<VS, L, StaticEntry<VS, L, HalfwayBouncebackBC<VS, L>, detail::Everywhere>>;

} // namespace lbm::bcs
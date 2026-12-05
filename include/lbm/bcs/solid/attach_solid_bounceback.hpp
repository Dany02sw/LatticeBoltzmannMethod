#pragma once

#include <tuple>
#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>
#include <lbm/bcs/detail/concepts.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>

namespace lbm::bcs {

    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, detail::MaskPredicate<VS::D> Predicate, typename... Entries>
    [[nodiscard]] constexpr auto attachSolidBounceback(std::tuple<Entries...> static_entries, Predicate solid_owns) noexcept {
        return std::tuple_cat(
            std::move(static_entries),
            std::tuple{makeStaticEntry<VS, L, HalfwayBounceback<VS, L>>(solid_owns)}
        );
    }

} // namespace lbm::bcs
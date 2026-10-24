#pragma once

#include <tuple>
#include <utility>
#include <optional>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/detail/foldable_bc.hpp>

namespace lbm::bcs {

    template <
        velocity::VelocitySet VS,
        grid::Layout<VS::D>   L,
        FoldablePolicy<VS, L> Policy,
        MaskPredicate<VS::D>  Predicate
    >
    struct FoldEntry {
        using PolicyType = Policy;
        Predicate owns;
    };


    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, FoldEntryLike<VS, L>... Entries>
    class FoldedBoundaryResolver {
        public:
            explicit constexpr FoldedBoundaryResolver(Entries... entries) noexcept :
                entries_{std::move(entries)...} {}

            [[nodiscard]] std::optional<grid::detail::DistrIndices> resolve(
                grid::detail::TopologyContext<VS, L> topology,
                PopIndex q,
                const Coords<VS::D>& raw_target
            ) const noexcept {
                std::optional<grid::detail::DistrIndices> result;
                std::apply(
                    [&] (const auto&... e) { (tryEntry(e, result, topology, q, raw_target), ...); },
                    entries_
                );
                return result;
            }


        private:
            std::tuple<Entries...> entries_;

            template <typename Entry>
            static void tryEntry(
                const Entry& entry,
                std::optional<grid::detail::DistrIndices>& result,
                grid::detail::TopologyContext<VS, L> topology,
                PopIndex q,
                const Coords<VS::D>& raw_target
            ) noexcept {
                if (!result && entry.owns(raw_target))
                    result = Entry::PolicyType::target(topology, q);
            }

    };

} // namespace lbm::bcs
#pragma once

#include <tuple>
#include <utility>
#include <optional>
#include <concepts>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/topology_context.hpp>
#include <lbm/grid/distr_indices.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/detail/concepts.hpp>


namespace lbm::bcs {

    template <
        velocity::VelocitySet        VS,
        grid::Layout<VS::D>          L,
        StaticBC<VS, L>              Policy,
        detail::MaskPredicate<VS::D> Predicate
    >
    struct StaticEntry {
        using PolicyType = Policy;
        Predicate owns;
    };

    template <
        velocity::VelocitySet        VS,
        grid::Layout<VS::D>          L,
        StaticBC<VS, L>              Policy,
        detail::MaskPredicate<VS::D> Predicate
    >
    [[nodiscard]] constexpr auto makeStaticEntry(Predicate owns) noexcept {
        return StaticEntry<VS, L, Policy, Predicate>{std::move(owns)};
    } 


    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, typename... Entries>
    class StaticDomainBCs {
        public:
            explicit constexpr StaticDomainBCs(Entries... entries) noexcept :
                entries_{std::move(entries)...} {}

            explicit constexpr StaticDomainBCs() noexcept requires(std::default_initializable<Entries> && ...) :
                entries_{} {}

            [[nodiscard]] std::optional<grid::DistrIndices> resolve(
                grid::TopologyContext<VS, L> topology,
                PopIndex q,
                const Coords<VS::D>& raw_target
            ) const noexcept {
                std::optional<grid::DistrIndices> result;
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
                std::optional<grid::DistrIndices>& result,
                grid::TopologyContext<VS, L> topology,
                PopIndex q,
                const Coords<VS::D>& raw_target
            ) noexcept {
                if (!result && entry.owns(raw_target))
                    result = Entry::PolicyType::targetIndices(topology, q, raw_target);
            }

    };


    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, typename Policy, typename Predicate, typename... Rest>
    StaticDomainBCs(StaticEntry<VS, L, Policy, Predicate>, Rest...) -> StaticDomainBCs<VS, L, StaticEntry<VS, L, Policy, Predicate>, Rest...>;


    template <typename... Entries>
    [[nodiscard]] constexpr auto makeStaticDomainBCs(std::tuple<Entries...> entries) noexcept {
        static_assert(sizeof...(Entries) > 0, "makeStaticDomainBCs requires at least one entry");
        return std::apply(
            [] (auto&&... e) { return StaticDomainBCs{std::forward<decltype(e)>(e)...}; },
            std::move(entries)
        );
    }

} // namespace lbm::bcs
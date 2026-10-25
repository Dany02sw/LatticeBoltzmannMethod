#pragma once

#include <tuple>
#include <utility>

#include <lbm/bcs/detail/concepts.hpp>

namespace lbm::bcs {

    template <detail::DynamicBCManagerLike Head, detail::DynamicBCManagerLike... Rest>
    class DomainBCs {
        public:
            static constexpr Dim D = Head::D;

            explicit DomainBCs(Head head, Rest... rest) :
                managers_{std::move(head), std::move(rest)...} {
                    static_assert(
                        (... && (Rest::D == D)),
                        "All BC managers must share the same grid physical dimension!"
                    );
                } 

            void applyBoundaryConditions() const noexcept {
                std::apply(
                    [](const auto&... m) { (m.apply(), ...); },
                    managers_
                );
            }

            [[nodiscard]] std::vector<Coords<D>> solidNodes() const {
                std::vector<Coords<D>> solid_nodes;
                std::apply(
                    [&] (const auto&... m) { (appendIfSolid(solid_nodes, m), ...); },
                    managers_
                );
                return solid_nodes;
            }


        private:
            std::tuple<Head, Rest...> managers_;

            template <typename Manager>
            static void appendIfSolid(std::vector<Coords<D>>& solid_nodes, const Manager& m) {
                if constexpr (detail::SolidBC<typename Manager::PolicyType>)
                    solid_nodes.insert(solid_nodes.end(), m.nodes().begin(), m.nodes().end());
            }
    };

} // namespace lbm::bcs

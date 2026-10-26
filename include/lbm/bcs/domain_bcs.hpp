#pragma once

#include <tuple>
#include <utility>

#include <lbm/bcs/detail/concepts.hpp>

namespace lbm::bcs {

    template <Dim D, detail::BCManagerLike... Managers>
    class DomainBCs {
        public:
            explicit DomainBCs(Managers... managers) :
                managers_{std::move(managers)...} {
                    static_assert(
                        (... && (Managers::D == D)),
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
            std::tuple<Managers...> managers_;

            template <typename Manager>
            static void appendIfSolid(std::vector<Coords<D>>& solid_nodes, const Manager& m) {
                if constexpr (detail::SolidBC<typename Manager::PolicyType>) {
                    const auto& nodes = m.nodes();
                    solid_nodes.insert(solid_nodes.end(), nodes().begin(), nodes().end());
                }
            }
    };

    template <detail::BCManagerLike Head, detail::BCManagerLike... Rest>
    DomainBCs(Head, Rest...) -> DomainBCs<Head::D, Head, Rest...>;

} // namespace lbm::bcs

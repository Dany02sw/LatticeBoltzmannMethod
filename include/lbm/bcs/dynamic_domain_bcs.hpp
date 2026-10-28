#pragma once

#include <tuple>
#include <utility>

#include <lbm/bcs/detail/concepts.hpp>

namespace lbm::bcs {

    template <Dim D, detail::DynamicBC... Managers>
    class DynamicDomainBCs {
        public:
            explicit DynamicDomainBCs(Managers... managers) noexcept :
                managers_{std::move(managers)...} {
                    static_assert(
                        (... && (Managers::D == D)),
                        "All Entries must share the same grid physical dimension!"
                    );
                } 

            void apply() const noexcept {
                std::apply(
                    [](const auto&... m) { (m.apply(), ...); },
                    managers_
                );
            }

        private:
            std::tuple<Managers...> managers_;

    };

    template <detail::DynamicBC Head, detail::DynamicBC... Rest>
    DynamicDomainBCs(Head, Rest...) -> DynamicDomainBCs<Head::D, Head, Rest...>;

} // namespace lbm::bcs

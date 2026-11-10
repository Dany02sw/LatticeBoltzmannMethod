#pragma once

#include <tuple>
#include <utility>

#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/detail/same_dim.hpp>

namespace lbm::bcs {

    template <Dim D_, DynamicBC... Managers>
    class DynamicDomainBCs {
        public:
            static constexpr Dim D = D_;

            explicit DynamicDomainBCs(Managers... managers) noexcept :
                managers_{std::move(managers)...} {
                    static_assert(detail::sameDim<D, Managers...>(),
                        "All DynamicBC managers must share the same grid physical dimension!"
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

    template <DynamicBC Head, DynamicBC... Rest>
    DynamicDomainBCs(Head, Rest...) -> DynamicDomainBCs<Head::D, Head, Rest...>;

    template <Dim D>
    using NoDynamicDomainBCs = DynamicDomainBCs<D>;

} // namespace lbm::bcs

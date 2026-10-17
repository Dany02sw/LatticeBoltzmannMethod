#pragma once

#include <tuple>
#include <utility>

#include <lbm/bcs/concepts.hpp>

namespace lbm::bcs {

    template <typename... Managers>
        requires (BCManagerLike<Managers> && ...)
    class DomainBCs {
        public:
            explicit DomainBCs(Managers... managers) :
                managers_{std::move(managers)...} {} 

            void applyBoundaryConditions() const noexcept {
                std::apply(
                    [](const auto&... m) { (m.apply(), ...); },
                    managers_
                );
            }

        private:
            std::tuple<Managers...> managers_;
    };

} // namespace lbm::bcs

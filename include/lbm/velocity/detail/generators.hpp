#pragma once

#include <stdexcept>

#include <lbm/types.hpp>
#include <lbm/linalg/operators/elementwise/sum.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>

namespace lbm::velocity::detail {

    using linalg::operator+;
    using linalg::operator-;


    enum class GeneratorKind {
        E1, E2, E3,
        E1PlusE2, E1MinusE2, E2PlusE3, E2MinusE3, E1PlusE3, E1MinusE3,
        E1PlusE2PlusE3, E1MinusE2PlusE3, E1PlusE2MinusE3, E1MinusE2MinusE3 
    };

    

    class Generators {
        public:
            template <Dim D>
            [[nodiscard]] static consteval Direction<D> getRest() noexcept { return Direction<D>{}; }

            template <Dim D>
            [[nodiscard]] static consteval Direction<D> get(GeneratorKind kind) {
                switch (kind) {
                    case GeneratorKind::E1: return truncate<D>(e1);
                    case GeneratorKind::E2: return truncate<D>(e2);
                    case GeneratorKind::E3: return truncate<D>(e3);

                    case GeneratorKind::E1PlusE2:  return truncate<D>(e1_plus_e2);
                    case GeneratorKind::E1MinusE2: return truncate<D>(e1_minus_e2);
                    case GeneratorKind::E2PlusE3:  return truncate<D>(e2_plus_e3);
                    case GeneratorKind::E2MinusE3: return truncate<D>(e2_minus_e3);
                    case GeneratorKind::E1PlusE3:  return truncate<D>(e1_plus_e3);
                    case GeneratorKind::E1MinusE3: return truncate<D>(e1_minus_e3);

                    case GeneratorKind::E1PlusE2PlusE3:   return truncate<D>(e1_plus_e2_plus_e3);
                    case GeneratorKind::E1MinusE2PlusE3:  return truncate<D>(e1_minus_e2_plus_e3);
                    case GeneratorKind::E1PlusE2MinusE3:  return truncate<D>(e1_plus_e2_minus_e3);
                    case GeneratorKind::E1MinusE2MinusE3: return truncate<D>(e1_minus_e2_minus_e3);
                }
            }

        private:
            static constexpr Direction<3> e1{1, 0, 0};
            static constexpr Direction<3> e2{0, 1, 0};
            static constexpr Direction<3> e3{0, 0, 1};

            static constexpr Direction<3> e1_plus_e2  = e1 + e2;
            static constexpr Direction<3> e1_minus_e2 = e1 - e2;
            static constexpr Direction<3> e2_plus_e3  = e2 + e3;
            static constexpr Direction<3> e2_minus_e3 = e2 - e3;
            static constexpr Direction<3> e1_plus_e3  = e1 + e3;
            static constexpr Direction<3> e1_minus_e3 = e1 - e3;

            static constexpr Direction<3> e1_plus_e2_plus_e3   = e1_plus_e2  + e3;
            static constexpr Direction<3> e1_minus_e2_plus_e3  = e1_minus_e2 + e3;
            static constexpr Direction<3> e1_plus_e2_minus_e3  = e1_plus_e2  - e3;
            static constexpr Direction<3> e1_minus_e2_minus_e3 = e1_minus_e2 - e3;

            template <Dim D>
            [[nodiscard]] static consteval Direction<D> truncate(const Direction<3>& direction) {
                Direction<D> truncated_direction;
                for (Dim d = 0; d < D; ++d) truncated_direction = direction[d];
                for (Dim d = D; d < 3; ++d) checkZeroEntry(direction[d]);
                return truncated_direction;
            }

            static consteval void checkZeroEntry(DirComp component) {
                if (component != DirComp(0))
                    throw std::invalid_argument("Non zero entry cannot be truncated. Check your generator inputs!");
            }

    };

} // namespace lbm::velocity::detail
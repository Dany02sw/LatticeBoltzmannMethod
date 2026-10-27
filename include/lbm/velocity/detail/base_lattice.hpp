#pragma once

#include <tbx/exceptions/not_implemented.hpp>

#include <lbm/types.hpp>

namespace lbm::velocity::detail {

    struct Vec3 {
        DirComp x;
        DirComp y;
        DirComp z;

        [[nodiscard]] constexpr Vec3 operator+(Vec3 other) const noexcept {
            return { 
                .x = x + other.x,
                .y = y + other.y,
                .z = z + other.z
            };
        }
        [[nodiscard]] constexpr Vec3 operator-() const noexcept {
            return { 
                .x = -x,
                .y = -y,
                .z = -z
            };
        }
        [[nodiscard]] constexpr Vec3 operator-(Vec3 other) const noexcept { return (*this) + (-other); }
    };

    static constexpr Vec3 e0{.x = 0, .y = 0, .z = 0 };

    static constexpr Vec3 e1{.x = 1, .y = 0, .z = 0 };
    static constexpr Vec3 e2{.x = 0, .y = 1, .z = 0 };
    static constexpr Vec3 e3{.x = 0, .y = 0, .z = 1 };

    static constexpr Vec3 e1_plus_e2  = e1 + e2;
    static constexpr Vec3 e1_minus_e2 = e1 - e2;
    static constexpr Vec3 e2_plus_e3  = e2 + e3;
    static constexpr Vec3 e2_minus_e3 = e2 - e3;
    static constexpr Vec3 e1_plus_e3  = e1 + e3;
    static constexpr Vec3 e1_minus_e3 = e1 - e3;

    static constexpr Vec3 e1_plus_e2_plus_e3   = e1_plus_e2  + e3;
    static constexpr Vec3 e1_minus_e2_plus_e3  = e1_minus_e2 + e3;
    static constexpr Vec3 e1_plus_e2_minus_e3  = e1_plus_e2  - e3;
    static constexpr Vec3 e1_minus_e2_minus_e3 = e1_minus_e2 - e3;


    struct LatticeWeights {
        public:
            Real rest      = sentinel;
            Real cartesian = sentinel;
            Real edge      = sentinel;
            Real corner    = sentinel;

        private:
            static constexpr Real sentinel = Real(-1); 
    };

    template <Dim D>
    auto extractDirectionAndOpposite() { tbx::except::NotImplemented{}; }

    template <Dim D>
    auto extractDirectionSet() { tbx::except::NotImplemented{}; }

    template <LatticeSize Q>
    auto extractWeightsSet() { tbx::except::NotImplemented{}; }

} // namespace lbm::velocity::detail
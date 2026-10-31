#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>
#include <lbm/velocity/detail/generator_kind.hpp>
#include <lbm/velocity/detail/lattice_weights.hpp>


namespace lbm::velocity {

    using D2Q5 = detail::SetDescriptor<
        2,
        std::array{
            detail::GeneratorKind::E1,
            detail::GeneratorKind::E2
        },
        detail::LatticeWeights{
            .rest      = Real(1) / 3,
            .cartesian = Real(1) / 6 
        }
    >;


    static_assert(D2Q5::Q == 5);

} // namespace lbm::velocity
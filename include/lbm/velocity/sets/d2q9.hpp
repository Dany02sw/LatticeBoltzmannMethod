#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>
#include <lbm/velocity/detail/generator_kind.hpp>
#include <lbm/velocity/detail/lattice_weights.hpp>


namespace lbm::velocity{

    using D2Q9 = detail::SetDescriptor<
        2,
        std::array{
            detail::GeneratorKind::E1,
            detail::GeneratorKind::E2,
            detail::GeneratorKind::E1PlusE2,
            detail::GeneratorKind::E1MinusE2
        },
        detail::LatticeWeights{
            .rest      = Real(4) / 9,
            .cartesian = Real(1) / 9,
            .edge      = Real(1) / 36 
        }
    >;


    static_assert(D2Q9::Q == 9);

} // namespace lbm::velocity

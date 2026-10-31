#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>
#include <lbm/velocity/detail/generator_kind.hpp>
#include <lbm/velocity/detail/lattice_weights.hpp>


namespace lbm::velocity{

    using D1Q3 = detail::SetDescriptor<
        1,
        std::array{
            detail::GeneratorKind::E1
        },
        detail::LatticeWeights{
            .rest      = Real(2) / 3,
            .cartesian = Real(1) / 6 
        }
    >;

    
    static_assert(D1Q3::Q == 3);

} // namespace lbm::velocity

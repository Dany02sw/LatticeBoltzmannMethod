#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>
#include <lbm/velocity/detail/generator_kind.hpp>
#include <lbm/velocity/detail/lattice_weights.hpp>


namespace lbm::velocity {

    using D3Q7 = detail::SetDescriptor<
        3,
        detail::cartesian_block,
        detail::LatticeWeights{
            .rest      = Real(1) / 4,
            .cartesian = Real(1) / 8 
        },
        Real(1) / 4
    >;


    static_assert(D3Q7::Q == 7);

} // namespace lbm::velocity
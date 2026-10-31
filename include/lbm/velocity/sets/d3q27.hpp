#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>
#include <lbm/velocity/detail/generator_kind.hpp>
#include <lbm/velocity/detail/concatenate.hpp>
#include <lbm/velocity/detail/lattice_weights.hpp>


namespace lbm::velocity {

    using D3Q27 = detail::SetDescriptor<
        3,
        detail::concatenate(
            detail::cartesian_block,
            detail::edge_block,
            detail::corner_block
        ),
        detail::LatticeWeights{
            .rest      = Real(8) / 27,
            .cartesian = Real(2) / 27,
            .edge      = Real(1) / 54,
            .corner    = Real(1) / 216 
        }
    >;


    static_assert(D3Q27::Q == 27);

} // namespace lbm::velocity
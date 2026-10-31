#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>
#include <lbm/velocity/detail/generator_kind.hpp>
#include <lbm/velocity/detail/concatenate.hpp>
#include <lbm/velocity/detail/lattice_weights.hpp>


namespace lbm::velocity{

    using D3Q19 = detail::SetDescriptor<
        3,
        detail::concatenate(
            detail::cartesian_block,
            detail::edge_block
        ),
        detail::LatticeWeights{
            .rest      = Real(1) / 3,
            .cartesian = Real(1) / 18,
            .edge      = Real(1) / 36
        }
    >;


    static_assert(D3Q19::Q == 19);

} // namespace lbm::velocity

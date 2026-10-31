#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>
#include <lbm/velocity/detail/generator_kind.hpp>
#include <lbm/velocity/detail/concatenate.hpp>
#include <lbm/velocity/detail/lattice_weights.hpp>


namespace lbm::velocity{

    using D3Q15 [[deprecated("Use D3Q19 or D3Q27 instead")]] = detail::SetDescriptor<
        3,
        detail::concatenate(
            detail::cartesian_block,
            detail::corner_block
        ),
        detail::LatticeWeights{
            .rest      = Real(2) / 9,
            .cartesian = Real(1) / 9,
            .corner    = Real(1) / 72 
        }
    >;


    // static_assert(D3Q15::Q == 15);

} // namespace lbm::velocity

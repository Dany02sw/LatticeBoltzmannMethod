#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>


namespace lbm::velocity{

    using D3Q15 [[deprecated("Use D3Q19 or D3Q27 instead")]] = detail::SetDescriptor<
        3, 15,
        std::array<detail::GeneratorKind, detail::pair_counts<15>>{
            detail::GeneratorKind::E1,
            detail::GeneratorKind::E2,
            detail::GeneratorKind::E3,
            detail::GeneratorKind::E1PlusE2PlusE3,
            detail::GeneratorKind::E1MinusE2PlusE3,
            detail::GeneratorKind::E1PlusE2MinusE3,
            detail::GeneratorKind::E1MinusE2MinusE3
        },
        detail::LatticeWeights{
            .rest      = Real(2) / 9,
            .cartesian = Real(1) / 9,
            .corner    = Real(1) / 72 
        }
    >;

} // namespace lbm::velocity

#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/detail/set_descriptor.hpp>


namespace lbm::velocity {

    using D3Q27 = detail::SetDescriptor<
        3, 27,
        std::array{
            detail::GeneratorKind::E1,
            detail::GeneratorKind::E2,
            detail::GeneratorKind::E3,
            detail::GeneratorKind::E1PlusE2,
            detail::GeneratorKind::E1MinusE2,
            detail::GeneratorKind::E2PlusE3,
            detail::GeneratorKind::E2MinusE3,
            detail::GeneratorKind::E1PlusE3,
            detail::GeneratorKind::E1MinusE3,
            detail::GeneratorKind::E1PlusE2PlusE3,
            detail::GeneratorKind::E1MinusE2PlusE3,
            detail::GeneratorKind::E1PlusE2MinusE3,
            detail::GeneratorKind::E1MinusE2MinusE3
        },
        detail::LatticeWeights{
            .rest      = Real(8) / 27,
            .cartesian = Real(2) / 27,
            .edge      = Real(1) / 54,
            .corner    = Real(1) / 216 
        }
    >;

} // namespace lbm::velocity
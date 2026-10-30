#pragma once

#include <array>
#include <lbm/types.hpp>


namespace lbm::velocity::detail {

    enum class GeneratorKind {
        E1, E2, E3,
        E1PlusE2, E1MinusE2, E2PlusE3, E2MinusE3, E1PlusE3, E1MinusE3,
        E1PlusE2PlusE3, E1MinusE2PlusE3, E1PlusE2MinusE3, E1MinusE2MinusE3 
    };

    
    inline constexpr std::array<GeneratorKind, 3> cartesian_block{
        GeneratorKind::E1,
        GeneratorKind::E2,
        GeneratorKind::E3
    };

    inline constexpr std::array<GeneratorKind, 6> edge_block{
        GeneratorKind::E1PlusE2,
        GeneratorKind::E1MinusE2,
        GeneratorKind::E2PlusE3,
        GeneratorKind::E2MinusE3,
        GeneratorKind::E1PlusE3,
        GeneratorKind::E1MinusE3
    };

    inline constexpr std::array<GeneratorKind, 4> corner_block{
        GeneratorKind::E1PlusE2PlusE3,
        GeneratorKind::E1MinusE2PlusE3,
        GeneratorKind::E1PlusE2MinusE3,
        GeneratorKind::E1MinusE2MinusE3,
    };

} // namespace lbm::velocity::detail
#pragma once

#include <vector>

namespace lbm::grid {
    
// Enum class for Grid Types ____________________________________________________________________
enum class Type{
    CARTESIAN,
    BLOCK
};

// Grid traits definitions _______________________________________________________________________

/// @brief Traits to determine the correct grid to create
/// @tparam GT template parameter for grit type
template <Type GT>
struct Traits;


// Grid traits ___________________________________________________________________
template<GridProperties GP>
using Grid = 

} /* lbm::grid */

#pragma once

#include <array>
#include <concepts>

#include "sets/d1q3.hpp"
#include "sets/d2q5.hpp"
#include "sets/d2q9.hpp"
#include "sets/d3q7.hpp"
#include "sets/d3q15.hpp"
#include "sets/d3q19.hpp"
#include "sets/d3q27.hpp"

namespace lbm::velocity{

    // --- Enum class for velocity sets ---
    enum class Type{
        D1Q3,
        D2Q5, D2Q9,
        D3Q7, D3Q15, D3Q19, D3Q27
    };

    // --- Traits ---
    /// @brief Traits for selecting the velocty type
    /// @tparam VT velocity set type
    template <Type VT>
    struct Traits;

    // specializations
    template <> struct Traits<Type::D1Q3>  { using type = D1Q3;  };
    template <> struct Traits<Type::D2Q5>  { using type = D2Q5;  };
    template <> struct Traits<Type::D2Q9>  { using type = D2Q9;  };
    template <> struct Traits<Type::D3Q7>  { using type = D3Q7;  };
    template <> struct Traits<Type::D3Q15> { using type = D3Q15; };
    template <> struct Traits<Type::D3Q19> { using type = D3Q19; };
    template <> struct Traits<Type::D3Q27> { using type = D3Q27; };

} /*lbm::velocity*/




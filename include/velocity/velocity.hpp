#pragma once

#include <velocity/validation.hpp>
#include <velocity/utils.hpp>
#include <velocity/sets/d1q3.hpp>
#include <velocity/sets/d2q5.hpp>
#include <velocity/sets/d2q9.hpp>
#include <velocity/sets/d3q7.hpp>
#include <velocity/sets/d3q15.hpp>
#include <velocity/sets/d3q19.hpp>
#include <velocity/sets/d3q27.hpp>


namespace lbm::velocity::detail {
    
    static_assert(VelocitySet1D<D1Q3>);

    static_assert(VelocitySet2D<D2Q5>);
    static_assert(VelocitySet2D<D2Q9>);

    static_assert(VelocitySet3D<D3Q7>);
    static_assert(VelocitySet3D<D3Q15>);
    static_assert(VelocitySet3D<D3Q19>);
    static_assert(VelocitySet3D<D3Q27>);

} // namespace lbm::velocity::detail




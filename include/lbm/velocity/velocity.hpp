#pragma once

#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/sets/d1q3.hpp>
#include <lbm/velocity/sets/d2q5.hpp>
#include <lbm/velocity/sets/d2q9.hpp>
#include <lbm/velocity/sets/d3q7.hpp>
#include <lbm/velocity/sets/d3q15.hpp>
#include <lbm/velocity/sets/d3q19.hpp>
#include <lbm/velocity/sets/d3q27.hpp>


namespace lbm::velocity::detail {
    
    static_assert(VelocitySet<D1Q3>);

    static_assert(VelocitySet<D2Q5>);
    static_assert(VelocitySet<D2Q9>);

    static_assert(VelocitySet<D3Q7>);
    static_assert(VelocitySet<D3Q15>);
    static_assert(VelocitySet<D3Q19>);
    static_assert(VelocitySet<D3Q27>);

} // namespace lbm::velocity::detail




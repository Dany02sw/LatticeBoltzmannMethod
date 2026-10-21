#pragma once

#include <lbm/types.hpp>
#include <lbm/linalg/operators/reduction.hpp>
#include <lbm/linalg/operators/binary/sum_op.hpp>
#include <lbm/grid/fields/populations_buffer.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::moments {

    template <velocity::VelocitySet VS>
    [[nodiscard]] Real computeDensity(const grid::PopulationsBuffer<VS::Q>& populations, Index idx) noexcept {        
        return linalg::reduction<linalg::SumOp>(populations.f(idx));
    }

} // namespace lbm::moments
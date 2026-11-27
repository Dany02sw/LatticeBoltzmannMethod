#pragma once

#include <stdexcept>

#include <tbx/linalg/operators/reduction.hpp>
#include <tbx/linalg/operators/binary/sum_op.hpp>
#include <tbx/linalg/operators/norm/norm_l2_squared.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/require.hpp>
#include <lbm/velocity/detail/lattice_weights.hpp>


namespace lbm::velocity::detail {

    template <LatticeSize Q>
    consteval void checkWeightsBounds(const WeightsSet<Q>& weights) {
        for(Real w_q : weights)
            require<std::domain_error>((Real(0) < w_q && w_q < Real(1)), "Input weights must be inside the interval [0, 1]!");
    }

    template <LatticeSize Q>
    consteval void checkWeightsSum(const WeightsSet<Q>& weights) {
        constexpr Real tol = Real(1e-12);
        constexpr Real one = Real(1);
        const     Real sum = tbx::linalg::reduction<tbx::linalg::SumOp>(weights);
        require<std::domain_error>((one - tol < sum) && (sum < one + tol), "Input weights must sum to 1!");
    }


    template <Dim D>
    [[nodiscard]] consteval Real selectWeight(const Direction<D>& direction, const LatticeWeights& weights) {
        const DimIndex direction_norm_squared = tbx::linalg::normL2Squared(direction);
        switch (direction_norm_squared) {
            case DimIndex(0): return weights.rest;
            case DimIndex(1): return weights.cartesian;
            case DimIndex(2): return weights.edge;
            case DimIndex(3): return weights.corner;
        }
    }

    template <Dim D, LatticeSize Q>
    [[nodiscard]] consteval WeightsSet<Q> extractWeightsSet(const DirectionSet<D, Q>& direction_set, const LatticeWeights& weights) {
        WeightsSet<Q> weights_set;
        for (PopIndex q = 0; q < Q; ++q)
            weights_set[q] = selectWeight(direction_set[q], weights);
        checkWeightsBounds(weights_set);
        checkWeightsSum(weights_set);
        return weights_set;
    }

} // namespace lbm::velocity::detail
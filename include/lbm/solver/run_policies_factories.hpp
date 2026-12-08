#pragma once

#include <utility>
#include <stdexcept>

#include <lbm/types.hpp>
#include <lbm/solver/concepts.hpp>
#include <lbm/convergence/concepts.hpp>
#include <lbm/convergence/default_convergence_criterion_factory.hpp>
#include <lbm/convergence/default_plateau_convergence_criterion_factory.hpp>
#include <lbm/grid/concepts.hpp>


namespace lbm::solver {

    template <convergence::CheckableCriterion Crit>
    class SteadyStateExecutionPolicy {
        public:
            explicit SteadyStateExecutionPolicy(Crit crit, Iteration max_it) :
                crit_{std::move(crit)}, max_it_{max_it} {}

            Iteration operator()(SteadyStateSolver<Crit> auto& solver) noexcept { return solver.solve(crit_, max_it_); }

            [[nodiscard]] const Crit& criterion() const noexcept { return crit_; }
        
        private:
            Crit crit_;
            Iteration max_it_;
    };

    template <convergence::CheckableCriterion Crit>
    [[nodiscard]] constexpr auto makeSteadyStateRunPolicy(Crit crit, Iteration max_it) {
        return SteadyStateExecutionPolicy<Crit>{std::move(crit), max_it};
    } 
    

    template <grid::FluidInfoProvider Dom>
    [[nodiscard]] constexpr auto makeDefaultSteadyStateRunPolicy(
        Dom& dom,
        Iteration max_it, Real tol, Iteration check_every, Iteration log_every
    ) noexcept {
        return makeSteadyStateRunPolicy(
            convergence::makeDefaultConvergenceCriterion(dom, tol, check_every, log_every),
            max_it
        );
    }


    template <grid::FluidInfoProvider Dom>
    [[nodiscard]] constexpr auto makeDefaultPlateauSteadyStateRunPolicy(
        Dom& dom,
        Iteration max_it, Real plateau_tol, Iteration lookback, Iteration check_every, Iteration log_every
    ) {
        return makeSteadyStateRunPolicy(
            convergence::makeDefaultPlateauConvergenceCriterion(dom, plateau_tol, lookback, check_every, log_every),
            max_it
        );
    }


    
    [[nodiscard]] constexpr auto makeFixedIterationRunPolicy(Iteration n_step) noexcept {
        return [n_step] (AdvancableSolver auto& solver) noexcept -> Iteration { return solver.advance(n_step); };
    }



    class ChunkAdvancePolicy {
        public:
            explicit ChunkAdvancePolicy(Iteration max_it, Iteration chunk_size) :
                chunk_size_{chunk_size}, n_chunks_{nChunksInit(max_it, chunk_size)}, remainder_{max_it % chunk_size} {}

            [[nodiscard]] Iteration nChunks()   const noexcept { return n_chunks_;  }
            [[nodiscard]] Iteration remainder() const noexcept { return remainder_; }

            Iteration advanceChunk(AdvancableSolver auto& solver)     const noexcept { return solver.advance(chunk_size_); }
            Iteration advanceRemainder(AdvancableSolver auto& solver) const noexcept { return solver.advance(remainder_);  }

        private:
            Iteration chunk_size_;
            Iteration n_chunks_;
            Iteration remainder_;

            [[nodiscard]] static Iteration nChunksInit(Iteration max_it, Iteration chunk_size) {
                if (chunk_size <= 0)
                    throw std::invalid_argument("Chunk size must be > 0");
                return max_it / chunk_size;
            }
    };

    [[nodiscard]] constexpr auto makeChunkAdvancePolicy(Iteration max_it, Iteration chunk_size) {
        return ChunkAdvancePolicy{max_it, chunk_size};
    }

} // namespace lbm::solver
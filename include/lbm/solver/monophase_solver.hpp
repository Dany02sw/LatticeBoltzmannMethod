#pragma once

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>

#include <lbm/velocity/concepts.hpp>

#include <lbm/grid/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/grid/grid_topology.hpp>
#include <lbm/grid/boundary_resolver_concept.hpp>

#include <lbm/equilibrium/concepts.hpp>
#include <lbm/collision/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/solver/detail/collision_step.hpp>

#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/dynamic_domain_bcs.hpp>
#include <lbm/bcs/default_static_domain_bcs.hpp>

#include <lbm/convergence/concepts.hpp>
#include <lbm/convergence/convergence_group.hpp>

#include <lbm/moments/initial_macro_state.hpp>

#include <lbm/linalg/operators/elementwise/sum.hpp>


namespace lbm::solver {

    template <
        velocity::VelocitySet                               VS,
        grid::Layout<VS::D>                                 L,
        equilibrium::EquilibriumPolicy                      EqPolicy,
        forcing::ForcingScheme<VS>                          Force,
        collision::CollisionalOperator<VS, Force, EqPolicy> CollOp,       
        bcs::DynamicBC                                      DynamicBCs = bcs::NoDynamicDomainBCs<VS::D>
    >
    class MonophaseSolver{
        public:
            template <
                grid::GridScalarField<VS::D>  Rho0,
                grid::GridVectorField<VS::D>  U0,
                grid::BoundaryResolver<VS, L> BR = bcs::DefaultStaticDomainBCs<VS, L>
            >
            explicit MonophaseSolver(
                grid::Grid<VS, L>& grid,
                EqPolicy eq_policy,
                CollOp collisional_operator,
                Force forcing_scheme,
                const moments::InitialMacroState<VS, Rho0, U0>& initial_macro_state,
                BR boundary_resolver                         = BR{},
                const GridBuffer<Coords<VS::D>>& solid_nodes = {},
                DynamicBCs dynamic_bcs                       = DynamicBCs{}
            ) noexcept :
                grid_{grid},
                collision_step_{
                    std::move(eq_policy),
                    std::move(collisional_operator),
                    std::move(forcing_scheme),
                    grid_.populations(),
                    grid_.macroState()
                },
                dynamic_bcs_{std::move(dynamic_bcs)},
                grid_topology_{grid::computeGridTopology<VS>(grid_.layout(), solid_nodes, boundary_resolver)}{
                    initializePopulations(initial_macro_state);
                    initializeMacroState(initial_macro_state);
                }


            void advance(Iteration n_steps) noexcept {
                for (Iteration it = 1; it <= n_steps; ++it)
                    step();
            }
            

            template <convergence::CheckableCriterion C>
            void solve(C& convergence_handler, Iteration max_it) noexcept {
                for(Iteration it = 1; it <= max_it; ++it) {
                    step();
                    if(convergence_handler.checkConvergence(it)) {
                        tbx::io::print("Converged reached at iteration: ", it);
                        break;
                    }
                }
            }


        private:
            grid::Grid<VS, L>& grid_;
            detail::CollisionStep<VS, EqPolicy, Force, CollOp>  collision_step_;
            DynamicBCs  dynamic_bcs_;

            const grid::GridTopology grid_topology_;

            void step() noexcept {
                grid_.macroState().swapVelocityBuffers();
                collisionStep();
                grid_.populations().swapBuffers();
                streamingStep();
                dynamic_bcs_.apply();
                grid_.populations().swapBuffers();
            }

            void collisionStep() noexcept {
                for(Index idx : grid_topology_.fluid_nodes)
                    collision_step_.collide(idx);
            }

            void streamingStep() noexcept {
                for (const grid::StreamingLink& link : grid_topology_.streaming_links)
                    grid_.populations().f_new(link.target.idx, link.target.q) = grid_.populations().f(link.source.idx, link.source.q); 
            }

            

            template <grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0>
            void initializePopulations(const moments::InitialMacroState<VS, Rho0, U0>& initial_macro_state) noexcept {
                for (Index idx = 0; idx < grid_.layout().gridVolume(); ++idx) {
                    const Coords<VS::D> coords      = grid_.layout().idxToCoords(idx);
                    const Populations<VS::Q> f_eq_0 = collision_step_.computeInitialEquilibriumDistribution(
                        initial_macro_state.rho0(coords),
                        initial_macro_state.u0(coords)
                    );
                    grid_.populations().initialize(idx, f_eq_0);
                }    
            }

            template <grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0>
            void initializeMacroState(const moments::InitialMacroState<VS, Rho0, U0>& initial_macro_state) noexcept {
                for (Index idx : grid_topology_.fluid_nodes) {
                    const Coords<VS::D> coords = grid_.layout().idxToCoords(idx);
                    grid_.macroState().initialize(
                        idx,
                        initial_macro_state.rho0(coords),
                        initial_macro_state.u0(coords)
                    );
                }     
            }

    };
} // namespace lbm::solver


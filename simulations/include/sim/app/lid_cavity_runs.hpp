#pragma once

#include <cstddef>
#include <source_location>
#include <format>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>

#include <sim/physics.hpp>
#include <sim/steady_state_run_settings.hpp>
#include <sim/lattice_instance_params.hpp>
#include <sim/cases/lid_cavity.hpp>
#include <sim/runners/run_forward.hpp>


namespace sim::app {

    namespace detail {
    
        template <lbm::velocity::VelocitySet VS>
        [[nodiscard]] constexpr Physics<VS::D> lidCavityPhysics() noexcept {
            return Physics<VS::D>{
                .Re    = lbm::Real(10),
                .rho_0 = lbm::Real(1),
                .u_0   = lbm::Field<VS::D>{}
            };
        }
    
    } // namespace detail
    

    template <lbm::velocity::VelocitySet VS>
    void runLidCavityForward(const std::source_location& src_loc = std::source_location::current()) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WallAxisIdx = 1;
        constexpr Physics<VS::D> physics = detail::lidCavityPhysics<VS>();
        constexpr SteadyStateRunSettings settings{
            .tol = lbm::Real(1e-8),
            .check_every = lbm::Iteration(1e3),
            .log_every   = lbm::Iteration(1e3)
        };
        constexpr LatticeRunParams run_params{ .n = lbm::Coord(64), .u = lbm::Real(1e-1), .max_it = lbm::Iteration(1e6) };
        const std::filesystem::path dir  = std::filesystem::path(src_loc.file_name()).parent_path();
        const std::filesystem::path path = (dir.empty() ? std::filesystem::path(".") : dir) / std::format("lid_cavity_Re{}.vti", physics.Re);
        runners::forwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithLidCavityInstance<VS, L, WallAxisIdx>{},
            path.string()
        );
    } 

} // namespace sim::app
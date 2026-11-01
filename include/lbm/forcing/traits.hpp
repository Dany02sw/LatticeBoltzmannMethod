#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/schemes/no_forcing.hpp>


namespace lbm::forcing {

    template <typename F>
    inline constexpr bool is_active_forcing_scheme_v = true;

    template <velocity::VelocitySet VS>
    inline constexpr bool is_active_forcing_scheme_v<NoForcing<VS>> = false;
    
} // namespace lbm::forcing
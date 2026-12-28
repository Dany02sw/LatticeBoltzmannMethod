// Hagen-Poiseuille Flow

#include <lbm/velocity/sets/sets_3d.hpp>
#include <sim/app/hagen_poiseuille_runs.hpp>

int main () {
    using VS = lbm::velocity::D3Q27;
    sim::app::runHagenPoiseuilleTests<VS>();
    sim::app::runHagenPoiseuilleForward<VS>();
    return 0;
}

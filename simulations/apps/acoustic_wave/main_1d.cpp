// Acoustic-Wave decay 1D

#include <lbm/velocity/sets/sets_1d.hpp>
#include <sim/app/acoustic_wave_runs.hpp>

int main () {
    using VS = lbm::velocity::D1Q3;
    sim::app::runAcousticWaveTests<VS>();
    sim::app::runAcousticWaveForward<VS>();
    return 0;
}

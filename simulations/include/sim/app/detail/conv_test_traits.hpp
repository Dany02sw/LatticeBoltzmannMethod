#pragma once

#include <lbm/types.hpp>
#include <sim/validation/descriptors/convergence_kind.hpp>
#include <sim/validation/descriptors/refinements_descriptors.hpp>

namespace sim::app::detail {

    template <lbm::Coord N0 = 2>
    using GridTestTraits = sim::validation::TestTraits<
        sim::validation::ConvergenceKind::GridRefinement,
        sim::validation::RefinementsRange<1, 5>,
        sim::validation::RefinementsTraits<N0, lbm::Coord(2), lbm::Real(1e-2)>
    >;

    using MachTestTraits = sim::validation::TestTraits<
        sim::validation::ConvergenceKind::MachNumber,
        sim::validation::RefinementsRange<3, 6>,
        sim::validation::RefinementsTraits<lbm::Real(1e-2), lbm::Real(0.5), lbm::Coord(32)>
    >;

} // namespace sim::app::detail
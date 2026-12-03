#pragma once

#include <lbm/types.hpp>
#include <sim/validation/descriptors/convergence_kind.hpp>
#include <sim/validation/descriptors/time_scale_kind.hpp>
#include <sim/validation/descriptors/test_traits.hpp>
#include <sim/validation/descriptors/refinements_descriptors.hpp>

namespace sim::app::detail {

    template <lbm::Coord N0 = 2, validation::TimeScaleKind TS = validation::TimeScaleKind::Diffusive>
    using GridTestTraits = sim::validation::TestTraits<
        sim::validation::ConvergenceKind::GridRefinement, TS,
        sim::validation::RefinementsRange<1, 5>,
        sim::validation::RefinementsTraits<N0, lbm::Coord(2), lbm::Real(1e-2)>
    >;

    template <validation::TimeScaleKind TS = validation::TimeScaleKind::Diffusive>
    using MachTestTraits = sim::validation::TestTraits<
        sim::validation::ConvergenceKind::MachNumber, TS,
        sim::validation::RefinementsRange<3, 6>,
        sim::validation::RefinementsTraits<lbm::Real(1e-2), lbm::Real(0.5), lbm::Coord(32)>
    >;

} // namespace sim::app::detail
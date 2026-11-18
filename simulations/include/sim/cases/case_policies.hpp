#pragma once

namespace sim::cases {

    template <
        typename DomainFactory,
        typename ICFactory,
        typename ForcingFactory,
        typename CollisionFactory,
        typename RunPolicyFactory
    >
    struct CasePolicies {
        DomainFactory    make_domain;
        ICFactory        make_ic;
        ForcingFactory   make_forcing;
        CollisionFactory make_collision;
        RunPolicyFactory make_run_poicies;
    };

} // namespace sim::cases
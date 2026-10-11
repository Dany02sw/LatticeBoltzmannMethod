#pragma once

#include "validation.hpp"

namespace lbm::obstacle {
    
    template <typename... Obstacles>
        requires(lbm::obstacle::Obstacle<Obstacles>&&...)
    struct ObstacleList{};
    
} /* lbm::obstacle */
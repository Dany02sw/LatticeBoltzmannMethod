#pragma once

#include <filesystem>
#include <format>
#include <string_view>

#include <lbm/types.hpp>

#include <sim/io/project_root.hpp>


namespace sim::io {

    [[nodiscard]] inline std::filesystem::path resultsPath(
        std::string_view case_tag, lbm::Coord n, lbm::Real Re, std::string_view ext
    ) {
        const std::filesystem::path dir = projectRoot() / "results" / case_tag;
        std::filesystem::create_directories(dir);
        return dir / std::format("{}_n{}_Re{}.{}", case_tag, n, Re, ext);
    }

} // namespace sim::io
#pragma once

#include <filesystem>
#include <format>
#include <string_view>

#include <lbm/types.hpp>

#include <sim/io/project_root.hpp>


namespace sim::io {

    template <lbm::Dim D>
    [[nodiscard]] inline std::filesystem::path resultsPath(
        std::string_view case_tag, lbm::GridVolume n, lbm::Real Re, std::string_view ext
    ) {
        const std::filesystem::path dir = projectRoot() / "results" / case_tag;
        std::filesystem::create_directories(dir);
        return dir / std::format("{}_d{}_n{}_Re{}.{}", case_tag, D, n, Re, ext);
    }

    template <lbm::Dim D>
    [[nodiscard]] inline std::filesystem::path vtiResultsPath(std::string_view case_tag, lbm::GridVolume n, lbm::Real Re) {
        return resultsPath<D>(case_tag, n, Re, "vti");
    }

    template <lbm::Dim D>
    [[nodiscard]] inline std::filesystem::path pvdResultsPath(std::string_view case_tag, lbm::GridVolume n, lbm::Real Re) {
        return resultsPath<D>(case_tag, n, Re, "pvd");
    }

} // namespace sim::io
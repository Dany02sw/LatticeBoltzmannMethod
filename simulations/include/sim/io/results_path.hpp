#pragma once

#include <filesystem>
#include <format>
#include <string_view>

#include <lbm/types.hpp>

#include <sim/io/project_root.hpp>


namespace sim::io {

    namespace detail {
    
        [[nodiscard]] inline std::filesystem::path makeDir(std::filesystem::path dir_tag) {
            std::filesystem::create_directories(dir_tag);
            return dir_tag;
        }
    
    } // namespace detail


    [[nodiscard]] inline std::filesystem::path resultsDir(std::string_view case_tag) {
        return detail::makeDir(projectRoot() / "results" / case_tag);
    }

    template <lbm::Dim D>
    [[nodiscard]] std::string resultsTag(std::string_view case_tag, lbm::GridVolume n, lbm::Real Re) {
        return std::format("{}_d{}_n{}_Re{}", case_tag, D, n, Re);
    }

    template <lbm::Dim D>
    [[nodiscard]] std::filesystem::path resultsPath(
        std::string_view case_tag, lbm::GridVolume n, lbm::Real Re, std::string_view ext
    ) {
        return resultsDir(case_tag) / std::format("{}.{}", resultsTag<D>(case_tag, n, Re), ext);
    }

    template <lbm::Dim D>
    [[nodiscard]] inline std::filesystem::path vtiResultsPath(std::string_view case_tag, lbm::GridVolume n, lbm::Real Re) {
        return resultsPath<D>(case_tag, n, Re, "vti");
    }

    [[nodiscard]] inline std::filesystem::path pvdResultsDir(std::string_view case_tag, std::string_view run_tag) {
        return detail::makeDir(resultsDir(case_tag) / run_tag);
    }

} // namespace sim::io
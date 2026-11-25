#pragma once

#include <filesystem>
#include <tbx/fs/project_root.hpp>


namespace sim::io {

    [[nodiscard]] inline const std::filesystem::path& projectRoot() {
        static const std::filesystem::path root = tbx::fs::findProjectRoot(".lbm-root");
        return root;
    }

} // namespace sim::io
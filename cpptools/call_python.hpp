#pragma once

#include <cstdlib>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifndef _WIN32
#include <sys/wait.h>
#endif

namespace cpptls {

    namespace detail {

        /// Decode the raw std::system() status into the actual process exit code.
        inline int exit_code_from_system_status(int status) {
        #ifdef _WIN32
            return status; // on Windows, std::system() already returns the exit code directly
        #else
            if (WIFEXITED(status)) {
                return WEXITSTATUS(status);
            }
            return status; // killed by signal or similar: no meaningful exit code to extract
        #endif
        }

        } // namespace detail

        /**
        * Invoke an installed lbm-* Python command (see tools/) as a subprocess.
        *
        * Meant for infrequent, end-of-run calls (validation plots, rate summaries) —
        * NOT for anything inside the timestep loop: every call pays full Python
        * interpreter startup cost (tens of milliseconds), which is irrelevant once
        * per run but would dominate if called every iteration.
        *
        * Requires `command` to be on PATH — i.e. the project's venv must be active
        * (or its bin/ directory added to PATH) in the environment that runs the
        * solver binary. Throws std::runtime_error if the command exits non-zero.
        */
        inline void call_python_tool(const std::string& command, const std::vector<std::string>& args = {}) {
            std::ostringstream cmd;
            cmd << command;
            for (const auto& a : args) {
                cmd << " \"" << a << "\"";
            }
            const int raw_status = std::system(cmd.str().c_str());
            const int exit_code = detail::exit_code_from_system_status(raw_status);
            if (exit_code != 0) {
                throw std::runtime_error("lbm::utils::call_python_tool: '" + cmd.str() +
                                        "' exited with code " + std::to_string(exit_code));
            }
        }

} // namespace cpptls
#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/layout/concepts.hpp>
#include <lbm/grid/fields/fields.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::grid {

    template <velocity::VelocitySet VS, typename L>
        requires Layout<L, VS::D>
    class Grid {
        public:
            template <typename... Args>
            explicit Grid(Args&&... args) :
                layout_{std::forward<Args>(args)...},
                populations_{layout_.gridVolume()},
                macro_state_{layout_.gridVolume()} {}

            [[nodiscard]] const L& layout() const noexcept { return layout_; }

            [[nodiscard]] const PopulationsBuffer<VS::Q>& populations() const noexcept { return populations_; }
            [[nodiscard]]       PopulationsBuffer<VS::Q>& populations()       noexcept { return populations_; }

            [[nodiscard]] const MacroStateBuffer<VS::D>& macroState() const noexcept { return macro_state_; }
            [[nodiscard]]       MacroStateBuffer<VS::D>& macroState()       noexcept { return macro_state_; }


        private:
            L layout_;
            PopulationsBuffer<VS::Q> populations_;
            MacroStateBuffer<VS::D>  macro_state_;

    };

} // namespace lbm::grid  
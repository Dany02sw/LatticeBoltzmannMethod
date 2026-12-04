#pragma once

#include <concepts>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/fields/populations_buffer.hpp>
#include <lbm/grid/fields/macro_state_buffer.hpp>
#include <lbm/velocity/concepts.hpp>


namespace lbm::grid {

    template <velocity::VelocitySet VS, Layout<VS::D> L>
    class Grid {
        public:
            template <typename... LayoutArgs>
                requires std::constructible_from<L, LayoutArgs...>
            explicit Grid(LayoutArgs&&... layout_args) :
                layout_{std::forward<LayoutArgs>(layout_args)...},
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
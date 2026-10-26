#pragma once

#include <lbm/types.hpp>
#include <lbm/bcs/detail/concepts.hpp>
#include <lbm/bcs/detail/solid_boundary_tag.hpp>
#include <lbm/bcs/detail/collect_masked_nodes.hpp>

namespace lbm::bcs {

    template <Dim D_, detail::MaskPredicate<D_> Predicate>
    class SolidRegion {
        public:
            static constexpr Dim D = D_;

            explicit SolidRegion(const Coords<D_>& sizes, Predicate&& mask_predicate) :
                sizes_{sizes},
                mask_predicate_{mask_predicate} {}

            static void apply() noexcept {}

            [[nodiscard]] const std::vector<Coords<D>>& nodes() const noexcept {
                return detail::collectMaskedNodes(sizes_, mask_predicate_);
            }

            using PolicyType       = detail::SolidBoundaryTag; 

        private:
            const Coords<D> sizes_;
            Predicate mask_predicate_;
    }; 

} // namespace lbm::bcs
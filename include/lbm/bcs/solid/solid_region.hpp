#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/solid/detail/collect_masked_nodes.hpp>


namespace lbm::bcs {

    template <Dim D_, MaskPredicate<D_> Predicate>
    class SolidRegion {
        public:
            static constexpr Dim D = D_;

            explicit SolidRegion(const Coords<D_>& sizes, Predicate mask_predicate) :
                sizes_{sizes},
                mask_predicate_{std::move(mask_predicate)} {}


            [[nodiscard]] GridBuffer<Coords<D>> nodes() const {
                return detail::collectMaskedNodes(sizes_, mask_predicate_);
            }


        private:
            const Coords<D> sizes_;
            Predicate mask_predicate_;

    };

    
    template <Dim D, MaskPredicate<D> Predicate>
    [[nodiscard]] constexpr auto makeSolidRegion(const Coords<D>& sizes, Predicate p) noexcept {
        return SolidRegion<D, Predicate>{sizes, std::move(p)};
    }

} // namespace lbm::bcs
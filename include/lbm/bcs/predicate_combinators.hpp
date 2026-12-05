#pragma once

#include <tuple>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/bcs/detail/concepts.hpp>

namespace lbm::bcs {

    template <Dim D, detail::MaskPredicate<D> Predicate>
    struct Not {
        Predicate predicate;
        [[nodiscard]] constexpr bool operator()(const Coords<D>& c) const noexcept {
            return !predicate(c);
        }
    };

    template <Dim D, detail::MaskPredicate<D> Predicate>
    [[nodiscard]] constexpr auto makeNot(Predicate p) noexcept {
        return Not<D, Predicate>{std::move(p)};
    }


    namespace detail {
        enum class CombineOp { And, Or };
    }

    template <Dim D, detail::CombineOp Op, detail::MaskPredicate<D>... Predicates>
    struct Combine {
        std::tuple<Predicates...> predicates;
        [[nodiscard]] constexpr bool operator()(const Coords<D>& c) const noexcept {
            return std::apply(
                [&](const auto&... p) {
                    if constexpr (Op == detail::CombineOp::And) return (p(c) && ...);
                    else                                        return (p(c) || ...);
                },
                predicates
            );
        }
    };

    template <Dim D, detail::MaskPredicate<D>... Predicates>
    using And = Combine<D, detail::CombineOp::And, Predicates...>;

    template <Dim D, detail::MaskPredicate<D>... Predicates>
    using Or = Combine<D, detail::CombineOp::Or, Predicates...>;

    
    template <Dim D, detail::MaskPredicate<D>... Predicates>
    [[nodiscard]] constexpr auto makeAnd(Predicates... p) noexcept {
        return And<D, Predicates...>{std::tuple{std::move(p)...}};
    }

    template <Dim D, detail::MaskPredicate<D>... Predicates>
    [[nodiscard]] constexpr auto makeOr(Predicates... p) noexcept {
        return Or<D, Predicates...>{std::tuple{std::move(p)...}};
    }

} // namespace lbm::bcs
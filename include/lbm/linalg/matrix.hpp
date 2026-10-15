#pragma once 

#include <cstddef>
#include <cassert>
#include <array>
#include <span>

#include <lbm/linalg/operators/inner.hpp>
#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/detail/type_traits.hpp>

namespace lbm::linalg {
    
    template <detail::Arithmetic T, std::size_t R, std::size_t C>
    class Matrix{
        public:
            inline static constexpr std::size_t N = R * C;
            
            constexpr Matrix() noexcept = default;
            constexpr Matrix(const std::array<std::array<T, C>, R>& rows_) {
                for(std::size_t i = 0; i < R; ++i)
                    for(std::size_t j = 0; j < C; ++j)
                        data_[index(i,j)] = rows_[i][j];
            }

            [[nodiscard]] constexpr T operator()(std::size_t i, std::size_t j) const noexcept {
                return const_cast<Matrix*>(this) -> operator()(i, j);
            }
            [[nodiscard]] constexpr T& operator()(std::size_t i, std::size_t j) noexcept {
                assertIndices(i, j);
                return data_[index(i,j)];
            }

            [[nodiscard]] static constexpr std::size_t size() noexcept { return N; }
            [[nodiscard]] static constexpr std::size_t rows() noexcept { return R; }
            [[nodiscard]] static constexpr std::size_t cols() noexcept { return C; }

            [[nodiscard]] constexpr std::span<const T, C> row(std::size_t i) const noexcept {
                assertRowIndex(i);
                return getSpan<const T, C>(rowOffset(i));
            }
            [[nodiscard]] constexpr std::span<const T, N> flat() const noexcept {
                return getSpan<const T, N>(0);
            }

        private:
            std::array<T, N> data_{};

            [[nodiscard]] static constexpr std::size_t index(std::size_t i, std::size_t j) noexcept { return rowOffset(i) + j; }
            [[nodiscard]] static constexpr std::size_t rowOffset(std::size_t i)            noexcept { return i * C; }

            template <typename Type, std::size_t Size>
            [[nodiscard]] constexpr std::span<Type, Size> getSpan(std::size_t offset) const noexcept {
                return std::span<Type, Size>(data_.data() + offset, Size);
            }

            static constexpr void assertIndices(
                [[maybe_unused]] std::size_t i,
                [[maybe_unused]] std::size_t j
            ) noexcept {
                assertRowIndex(i);
                assertColIndex(j);
            }
            static constexpr void assertRowIndex([[maybe_unused]] std::size_t i) noexcept {
                assert(i < R && "ERROR: row index out of bound!");
            }
            static constexpr void assertColIndex([[maybe_unused]] std::size_t j) noexcept {
                assert(j < C && "ERROR: col index out of bound!");
            }
    };




    template <typename A, typename B, std::size_t R, std::size_t C>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr detail::array_result_t<A, B, R> operator*(const Matrix<A,R,C>& M, const std::array<B, C>& v) noexcept {
        detail::array_result_t<A, B, R> result{};
        for(std::size_t i = 0; i < R; ++i)
            result[i] = inner(M.row(i), std::span<const B, C>(v));
        return result;
    }

    template<typename A, typename B, std::size_t R, std::size_t C>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::common_type_t<A,B> inner(
        const Matrix<A, R, C>& a,
        const Matrix<B, R, C>& b
    ) noexcept {
        return inner(a.flat(), b.flat());
    }


    template<typename A, typename B, std::size_t R, std::size_t C>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::common_type_t<A,B> doubleContraction(
        const Matrix<A, R, C>& a,
        const Matrix<B, R, C>& b
    ) noexcept {
        return inner(a, b);
    }

} // namespace lbm::linalg
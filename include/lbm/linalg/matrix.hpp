#pragma once 

#include <cstddef>
#include <cassert>
#include <array>
#include <type_traits>

#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg {
    
    template <typename T, std::size_t R, std::size_t C>
    requires detail::Arithmetic<T>
    class Matrix{
        public:
            constexpr Matrix() noexcept = default;
            constexpr Matrix(const std::array<std::array<T, C>, R>& rows_){
                for(std::size_t i = 0; i < R; ++i)
                    for(std::size_t j = 0; j < C; ++j)
                        data_[index(i,j)] = rows_[i][j];
            }

            [[nodiscard]] constexpr T operator()(std::size_t i, std::size_t j) const noexcept{
                assert(i < R && j < C && "ERROR: at least one index eceeds the sizes of the matrix!");
                return data_[index(i,j)];
            }
            [[nodiscard]]constexpr T& operator()(std::size_t i, std::size_t j) noexcept{
                assert(i < R && j < C && "ERROR: at least one index eceeds the sizes of the matrix!");
                return data_[index(i,j)];
            }

            [[nodiscard]] static constexpr std::size_t rows() noexcept { return R; }
            [[nodiscard]] static constexpr std::size_t cols() noexcept { return C; }

        private:

            std::array<T, R*C> data_{};

            [[nodiscard]] constexpr std::size_t index(std::size_t i, std::size_t j) const noexcept { return i*C + j; }
    };


    template <typename A, typename B, std::size_t R, std::size_t C>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<std::common_type_t<A, B>, R> operator*(const Matrix<A,R,C>& M, const std::array<B, C>& v) noexcept {
        using result_t = std::common_type_t<A, B>;
        std::array<result_t, R> result{};
        
        for(std::size_t i = 0; i < R; ++i){
            result_t sum{};
            for(std::size_t j = 0; j < C; ++j)
                sum += M(i,j)*v[j];
            result[i] = sum;
        }

        return result;
    }

} // namespace lbm::linalg
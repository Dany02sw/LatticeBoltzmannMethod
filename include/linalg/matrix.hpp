#pragma once 

#include <cstddef>
#include <cassert>
#include <array>

namespace lbm::linalg {
    
    template <typename T, std::size_t R, std::size_t C>
    class Matrix{
        public:

            constexpr Matrix() noexcept = default;
            constexpr Matrix(const std::array<std::array<T, C>, R>& rows){
                for(std::size_t i = 0; i < R; ++i)
                    for(std::size_t j = 0; j < C; ++j)
                        data_[index(i,j)] = rows[i][j];
            }

            constexpr T operator()(std::size_t i, std::size_t j) const noexcept{
                assert(i < R && j < C && "ERROR: at least one index eceeds the sizes of the matrix!");
                return data_[index(i,j)];
            }
            constexpr T& operator()(std::size_t i, std::size_t j) noexcept{
                assert(i < R && j < C && "ERROR: at least one index eceeds the sizes of the matrix!");
                return data_[index(i,j)];
            }

            std::array<T, R> operator*(const std::array<T, C>& v) const noexcept{
                std::arrray<T, R> result{};
                for(std::size_t i = 0; i < R; ++i){
                    T sum{};
                    for(std::size_t j = 0; j < C; ++j)
                        sum += (*this)(i,j)*v[j];
                    result[i] = sum;
                }

                return result;
            }

            std::size_t rows() const noexcept { return R; }
            std::size_t cols() const noexcept { return C; }

        private:

            std::array<T, R*C> data_{};

            constexpr std::size_t index(int i, int j) const { return i*C + j; }
    };

} // namespace lbm::linalg
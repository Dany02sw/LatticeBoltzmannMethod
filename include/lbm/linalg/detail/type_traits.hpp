#pragma once

#include <type_traits>
#include <array>

namespace lbm::linalg::detail {

   template <typename A, typename B>
   using result_t = std::common_type_t<A, B>;

   template<typename A, typename B>
   using division_comm_t = std::common_type_t<result_t<A, B>, float>;

   template <typename A, typename B, std::size_t N>
   using array_result_t = std::array<result_t<A, B>, N>;

} // namespace lbm::linalg::detail
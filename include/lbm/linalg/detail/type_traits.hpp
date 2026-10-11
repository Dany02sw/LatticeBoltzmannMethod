#pragma once

#include <type_traits>

namespace lbm::linalg::detail {

   template<typename A, typename B>
   using division_comm_t = std::common_type_t<A, B, float>;

} // namespace lbm::linalg::detail
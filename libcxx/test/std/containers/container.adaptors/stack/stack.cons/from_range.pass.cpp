//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// UNSUPPORTED: c++03, c++11, c++14, c++17, c++20

#include <list>
#include <stack>
#include <vector>

#include "../../from_range_container_adaptors.h"
#include "test_macros.h"

// template<container-compatible-range<T> R> stack(from_range_t, R&& rg); // since C++23
// template<container-compatible-range<T> R, class Alloc>
//   stack(from_range_t, R&& rg, const Alloc&); // since C++23

TEST_CONSTEXPR_CXX26 bool test() {
  for_all_iterators_and_allocators<int>([]<class Iter, class Sent, class Alloc>() {
    test_container_adaptor<std::stack, std::deque, int, Iter, Sent, Alloc>();
    // Also cover other valid underlying containers, including a non-random-access one.
    test_container_adaptor<std::stack, std::vector, int, Iter, Sent, Alloc>();
    test_container_adaptor<std::stack, std::list, int, Iter, Sent, Alloc>();
  });
  test_container_adaptor_move_only<std::stack>();

  static_assert(test_constraints<std::stack, int, double>());

  if (!std::is_constant_evaluated()) {
    test_exception_safety_throwing_copy<std::stack>();
    test_exception_safety_throwing_allocator<std::stack, int>();
  }

  return true;
}

int main(int, char**) {
  test();
#if TEST_STD_VER >= 26
  static_assert(test());
#endif

  return 0;
}

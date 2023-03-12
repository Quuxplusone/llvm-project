//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// <deque>

// value_type displace_front();

#include <deque>
#include <cassert>

#include "test_macros.h"
#include "test_allocator.h"
#include "min_allocator.h"
#include "MoveOnly.h"


TEST_CONSTEXPR_CXX26 bool tests()
{
    {
        std::deque<int> c;
        c.push_back(1);
        c.push_back(2);
        assert(c.size() == 2);
        int x = c.displace_front();
        assert(x == 1);
        assert(c.size() == 1);
        x = c.displace_front();
        assert(x == 2);
        assert(c.size() == 0);
    }
#if TEST_STD_VER >= 11
    {
        std::deque<int, min_allocator<int>> c;
        c.push_back(1);
        assert(c.size() == 1);
        int x = c.displace_back();
        assert(x == 1);
        assert(c.size() == 0);
    }
    {
        std::deque<MoveOnly, min_allocator<MoveOnly>> c;
        c.push_back(1);
        assert(c.size() == 1);
        MoveOnly x = c.displace_back();
        assert(x == 1);
        assert(c.size() == 0);
    }
#endif
    return true;
}

int main(int, char**)
{
    tests();
#if TEST_STD_VER >= 26
    static_assert(tests());
#endif
    return 0;
}

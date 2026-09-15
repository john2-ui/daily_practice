/** @file demo.hpp
 * @brief 示例 Counter 的测试；用于验证完整正向评分路径。
 */
#pragma once
#include "check.hpp"
/** @brief 验证正常增加。 */
inline void basic() {
    daily::Counter c;
    CHECK(c.add(3) == 0);
    CHECK(c.value() == 3);
}
/** @brief 验证零增量。 */
inline void edge() {
    daily::Counter c;
    CHECK(c.add(0) == 0);
    CHECK(c.value() == 0);
}
/** @brief 与串行整数模型对拍。 */
inline void model() {
    daily::Counter c;
    std::mt19937_64 rng(lab::seed);
    int expected = 0;
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        int d = static_cast<int>(rng() % 100);
        CHECK(c.add(d) == expected);
        expected += d;
        CHECK(c.value() == expected);
    }
}
/** @brief 并发增量必须全部保留。 */
inline void stress() {
    daily::Counter c;
    lab::parallel(4, [&](std::size_t) {
        for (std::size_t i = 0; i < lab::iterations; ++i) c.add(1);
    });
    CHECK(c.value() == static_cast<int>(4 * lab::iterations));
}

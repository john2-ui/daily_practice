/** @file striped.hpp
 * @brief striped 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    StripedCounter c;
    CHECK(c.sum() == 0);
    c.add(0, 3);
    c.add(3, 4);
    CHECK(c.sum() == 7);
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    StripedCounter c;
    c.add(2, 0);
    CHECK(c.sum() == 0);
    THROWS(c.add(4, 1), std::out_of_range);
    THROWS(c.add(100, 1), std::out_of_range);
    CHECK(c.sum() == 0);
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    StripedCounter c;
    std::mt19937_64 rng(lab::seed);
    std::uint64_t sum = 0;
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        auto v = rng() % 100;
        c.add(rng() % 4, v);
        sum += v;
        CHECK(c.sum() == sum);
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    StripedCounter c;
    lab::parallel(5, [&](std::size_t id) {
        for (std::size_t i = 0; i < lab::iterations; ++i) {
            if (id < 4)
                c.add(id, 1);
            else
                CHECK(c.sum() <= 4 * lab::iterations);
            lab::perturb(i);
        }
    });
    CHECK(c.sum() == 4 * lab::iterations);
}

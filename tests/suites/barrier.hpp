/** @file barrier.hpp
 * @brief barrier 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    Barrier b(2);
    std::array<int, 2> data{};
    lab::parallel(2, [&](std::size_t id) {
        data[id] = 1;
        b.arrive_and_wait();
        CHECK(data[0] == 1 && data[1] == 1);
    });
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    THROWS(Barrier(0), std::invalid_argument);
    Barrier b(1);
    for (int i = 0; i < 100; ++i) b.arrive_and_wait();
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    std::mt19937_64 rng(lab::seed);
    for (int run = 0; run < 6; ++run) {
        const std::size_t n = 2 + rng() % 4;
        Barrier b(n);
        std::vector<int> data(n);
        lab::parallel(n, [&](std::size_t id) {
            for (int round = 1; round <= 20; ++round) {
                data[id] = round;
                b.arrive_and_wait();
                for (auto v : data) CHECK(v == round);
                b.arrive_and_wait();
            }
        });
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    Barrier b(4);
    std::array<std::uint64_t, 4> data{};
    lab::parallel(4, [&](std::size_t id) {
        for (std::size_t round = 1; round <= lab::iterations; ++round) {
            lab::perturb(round + id);
            data[id] = round;
            b.arrive_and_wait();
            for (auto v : data) CHECK(v == round);
            b.arrive_and_wait();
        }
    });
}

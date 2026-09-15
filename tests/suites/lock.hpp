/** @file lock.hpp
 * @brief lock 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    Lock lock;
    int value = 0;
    {
        std::lock_guard<Lock> guard(lock);
        ++value;
    }
    {
        std::lock_guard<Lock> guard(lock);
        ++value;
    }
    CHECK(value == 2);
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    Lock lock;
    try {
        std::lock_guard<Lock> guard(lock);
        throw std::runtime_error("probe");
    } catch (const std::runtime_error&) {
    }
    std::lock_guard<Lock> guard(lock);
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    Lock lock;
    std::mt19937_64 rng(lab::seed);
    std::int64_t value = 0, expected = 0;
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        auto delta = static_cast<int>(rng() % 31) - 15;
        expected += delta;
        std::lock_guard<Lock> guard(lock);
        value += delta;
        CHECK(value == expected);
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    Lock lock;
    std::uint64_t value = 0;
    std::atomic<int> inside{0};
    lab::parallel(4, [&](std::size_t) {
        for (std::size_t i = 0; i < lab::iterations; ++i) {
            std::lock_guard<Lock> guard(lock);
            CHECK(inside.fetch_add(1) == 0);
            auto previous = value;
            lab::perturb(i);
            value = previous + 1;
            CHECK(inside.fetch_sub(1) == 1);
        }
    });
    CHECK(value == 4 * lab::iterations);
}

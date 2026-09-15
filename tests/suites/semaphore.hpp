/** @file semaphore.hpp
 * @brief semaphore 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    Semaphore s(2);
    CHECK(s.try_acquire());
    CHECK(s.try_acquire());
    CHECK(!s.try_acquire());
    s.release();
    s.acquire();
    CHECK(!s.try_acquire());
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    THROWS(Semaphore(-1), std::invalid_argument);
    Semaphore s(0);
    CHECK(!s.try_acquire());
    std::atomic<bool> entered{false};
    auto task = std::async(std::launch::async, [&] {
        entered = true;
        s.acquire();
    });
    while (!entered) std::this_thread::yield();
    CHECK(task.wait_for(std::chrono::milliseconds(20)) == std::future_status::timeout);
    s.release();
    task.get();
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    Semaphore s(0);
    int permits = 0;
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        if (rng() % 2) {
            s.release();
            ++permits;
        } else {
            CHECK(s.try_acquire() == (permits > 0));
            if (permits > 0) --permits;
        }
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    Semaphore s(2);
    std::atomic<int> inside{0};
    std::atomic<std::uint64_t> count{0};
    lab::parallel(6, [&](std::size_t) {
        for (std::size_t i = 0; i < lab::iterations; ++i) {
            s.acquire();
            CHECK(inside.fetch_add(1) < 2);
            lab::perturb(i);
            ++count;
            CHECK(inside.fetch_sub(1) > 0);
            s.release();
        }
    });
    CHECK(count == 6 * lab::iterations);
    CHECK(s.try_acquire());
    CHECK(s.try_acquire());
    CHECK(!s.try_acquire());
}

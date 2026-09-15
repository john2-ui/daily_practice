/** @file executor.hpp
 * @brief executor 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    ThreadPool pool(2);
    auto f = pool.submit([] { return 7; });
    CHECK(f.get() == 7);
    auto error = pool.submit([]() -> int { throw std::runtime_error("task"); });
    THROWS(error.get(), std::runtime_error);
    CHECK(pool.submit([] { return 9; }).get() == 9);
    pool.shutdown();
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    THROWS(ThreadPool(0), std::invalid_argument);
    std::future<int> result;
    {
        ThreadPool pool(1);
        result = pool.submit([] { return 3; });
    }
    CHECK(result.get() == 3);
    ThreadPool pool(1);
    pool.shutdown();
    pool.shutdown();
    THROWS(pool.submit([] { return 1; }), std::runtime_error);
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    ThreadPool pool(3);
    std::mt19937_64 rng(lab::seed);
    std::vector<std::pair<std::future<int>, int>> jobs;
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        int value = static_cast<int>(rng() % 1000);
        jobs.emplace_back(pool.submit([value] { return value * 2; }), value * 2);
    }
    pool.shutdown();
    for (auto& job : jobs) CHECK(job.first.get() == job.second);
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    ThreadPool pool(4);
    std::atomic<std::size_t> completed{0}, accepted{0};
    std::atomic<int> started{0};
    lab::parallel(5, [&](std::size_t id) {
        if (id < 4) {
            ++started;
            for (std::size_t i = 0; i < lab::iterations; ++i) {
                std::future<int> f;
                try {
                    f = pool.submit([&] {
                        ++completed;
                        return 7;
                    });
                    ++accepted;
                } catch (const std::runtime_error&) {
                    break;
                }
                CHECK(f.get() == 7);
                lab::perturb(i);
            }
        } else {
            while (started != 4) std::this_thread::yield();
            pool.shutdown();
        }
    });
    CHECK(completed == accepted);
    THROWS(pool.submit([] { return 1; }), std::runtime_error);
}

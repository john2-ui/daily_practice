/** @file logger.hpp
 * @brief logger 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    std::vector<int> output;
    AsyncLogger logger(2, [&](int value) { output.push_back(value); });
    CHECK(logger.log(1));
    CHECK(logger.log(2));
    logger.close();
    CHECK(output == (std::vector<int>{1, 2}));
    CHECK(!logger.log(3));
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    THROWS(AsyncLogger(0, [](int) {}), std::invalid_argument);
    std::vector<int> output;
    {
        AsyncLogger logger(1, [&](int value) { output.push_back(value); });
        CHECK(logger.log(7));
    }
    CHECK(output == std::vector<int>{7});
    AsyncLogger logger(1, [](int) {});
    logger.close();
    logger.close();
    CHECK(!logger.log(1));

    // 阻塞 sink 使队列确定满；close 必须唤醒等待空间的生产者，并排空已接受消息。
    std::atomic<bool> entered{false}, release_sink{false};
    std::vector<int> drained;
    AsyncLogger stalled(1, [&](int value) {
        entered = true;
        while (!release_sink) std::this_thread::yield();
        drained.push_back(value);
    });
    CHECK(stalled.log(1));
    while (!entered) std::this_thread::yield();
    CHECK(stalled.log(2));
    auto sender = std::async(std::launch::async, [&] { return stalled.log(3); });
    CHECK(sender.wait_for(std::chrono::milliseconds(20)) == std::future_status::timeout);
    auto closer = std::async(std::launch::async, [&] { stalled.close(); });
    CHECK(!sender.get());
    CHECK(closer.wait_for(std::chrono::milliseconds(20)) == std::future_status::timeout);
    release_sink = true;
    closer.get();
    CHECK(drained == (std::vector<int>{1, 2}));
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    std::vector<int> output, expected;
    AsyncLogger logger(3, [&](int value) { output.push_back(value); });
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        int v = static_cast<int>(rng() % 1000);
        expected.push_back(v);
        CHECK(logger.log(v));
    }
    logger.close();
    CHECK(output == expected);
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    std::vector<int> output;
    std::atomic<int> inside{0};
    AsyncLogger logger(3, [&](int value) {
        CHECK(inside.fetch_add(1) == 0);
        output.push_back(value);
        lab::perturb(value);
        CHECK(inside.fetch_sub(1) == 1);
    });
    lab::parallel(4, [&](std::size_t id) {
        for (std::size_t i = 0; i < lab::iterations; ++i)
            CHECK(logger.log(static_cast<int>(id * lab::iterations + i)));
    });
    logger.close();
    CHECK(output.size() == 4 * lab::iterations);
    std::array<int, 4> previous{{-1, -1, -1, -1}};
    std::set<int> seen;
    for (int v : output) {
        CHECK(v >= 0 && static_cast<std::size_t>(v) < 4 * lab::iterations);
        CHECK(seen.insert(v).second);
        auto id = static_cast<std::size_t>(v) / lab::iterations;
        int index = static_cast<int>(static_cast<std::size_t>(v) % lab::iterations);
        CHECK(index == previous[id] + 1);
        previous[id] = index;
    }
}

/** @file channel.hpp
 * @brief channel 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    Channel c(2);
    CHECK(c.send(1));
    CHECK(c.send(2));
    c.close();
    CHECK(c.receive() == 1);
    CHECK(c.receive() == 2);
    CHECK(!c.receive());
    CHECK(!c.send(3));
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    THROWS(Channel(0), std::invalid_argument);
    Channel empty(1);
    auto receiver = std::async(std::launch::async, [&] { return empty.receive(); });
    CHECK(receiver.wait_for(std::chrono::milliseconds(20)) == std::future_status::timeout);
    empty.close();
    CHECK(!receiver.get());
    empty.close();
    Channel full(1);
    CHECK(full.send(1));
    auto sender = std::async(std::launch::async, [&] { return full.send(2); });
    CHECK(sender.wait_for(std::chrono::milliseconds(20)) == std::future_status::timeout);
    full.close();
    CHECK(!sender.get());
    CHECK(full.receive() == 1);
    CHECK(!full.receive());
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    Channel c(8);
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        std::vector<int> expected;
        for (std::size_t j = 0, n = 1 + rng() % 8; j < n; ++j) {
            expected.push_back(static_cast<int>(rng() % 100));
            CHECK(c.send(expected.back()));
        }
        for (int value : expected) CHECK(c.receive() == value);
    }
    c.close();
    CHECK(!c.receive());
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    Channel c(3);
    const auto total = 4 * lab::iterations;
    std::vector<std::atomic<int>> seen(total);
    for (auto& s : seen) s = 0;
    std::atomic<int> producers{4};
    lab::parallel(8, [&](std::size_t id) {
        if (id < 4) {
            for (std::size_t i = 0; i < lab::iterations; ++i)
                CHECK(c.send(static_cast<int>(id * lab::iterations + i)));
            if (producers.fetch_sub(1) == 1) c.close();
        } else {
            while (auto value = c.receive()) {
                CHECK(*value >= 0 && static_cast<std::size_t>(*value) < total);
                CHECK(seen[*value].fetch_add(1) == 0);
                lab::perturb(*value);
            }
        }
    });
    for (auto& v : seen) CHECK(v == 1);
}

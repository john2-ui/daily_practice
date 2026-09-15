/** @file timer.hpp
 * @brief timer 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    TimerHeap t;
    t.add(1, 10);
    t.add(2, 5);
    CHECK(t.pop_due(4).empty());
    CHECK(t.pop_due(5) == std::vector<std::uint64_t>{2});
    CHECK(t.pop_due(10) == std::vector<std::uint64_t>{1});
    CHECK(t.pop_due(100).empty());
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    TimerHeap t;
    CHECK(!t.cancel(1));
    t.add(1, 0);
    t.add(1, 9);
    CHECK(t.pop_due(0).empty());
    t.add(2, 9);
    CHECK(t.pop_due(9) == (std::vector<std::uint64_t>{1, 2}));
    t.add(3, std::numeric_limits<std::uint64_t>::max());
    CHECK(t.cancel(3));
    CHECK(!t.cancel(3));
    CHECK(t.pop_due(std::numeric_limits<std::uint64_t>::max()).empty());
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    TimerHeap t;
    std::map<std::uint64_t, std::uint64_t> expected;
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        auto id = rng() % 32, deadline = rng() % 100;
        switch (rng() % 3) {
            case 0:
                t.add(id, deadline);
                expected[id] = deadline;
                break;
            case 1:
                CHECK(t.cancel(id) == (expected.erase(id) != 0));
                break;
            default: {
                std::vector<std::pair<std::uint64_t, std::uint64_t>> due;
                for (auto it = expected.begin(); it != expected.end();) {
                    if (it->second <= deadline) {
                        due.push_back({it->second, it->first});
                        it = expected.erase(it);
                    } else
                        ++it;
                }
                std::sort(due.begin(), due.end());
                std::vector<std::uint64_t> ids;
                for (auto p : due) ids.push_back(p.second);
                CHECK(t.pop_due(deadline) == ids);
            }
        }
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    TimerHeap t;
    for (std::size_t i = 0; i < lab::iterations; ++i) t.add(i, lab::iterations - i);
    auto result = t.pop_due(lab::iterations);
    CHECK(result.size() == lab::iterations);
    for (std::size_t i = 0; i < result.size(); ++i) CHECK(result[i] == lab::iterations - 1 - i);
    CHECK(t.pop_due(lab::iterations).empty());
}

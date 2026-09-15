/** @file counter.hpp
 * @brief counter 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    Counter c;
    CHECK(c.value() == 0);
    CHECK(c.add(3) == 0);
    CHECK(c.add(2) == 3);
    CHECK(c.value() == 5);
    AtomicMax m;
    m.update(8);
    m.update(3);
    CHECK(m.value() == 8);
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    Counter c;
    CHECK(c.add(0) == 0);
    CHECK(c.value() == 0);
    AtomicMax m;
    CHECK(m.value() == std::numeric_limits<std::int64_t>::min());
    m.update(-100);
    m.update(-200);
    CHECK(m.value() == -100);
    m.update(std::numeric_limits<std::int64_t>::max());
    CHECK(m.value() == std::numeric_limits<std::int64_t>::max());
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    Counter c;
    AtomicMax m;
    std::int64_t sum = 0, best = std::numeric_limits<std::int64_t>::min();
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        auto delta = static_cast<std::int64_t>(rng() % 100);
        CHECK(c.add(delta) == sum);
        sum += delta;
        auto v = static_cast<std::int64_t>(rng() % 20000) - 10000;
        best = std::max(best, v);
        m.update(v);
        CHECK(c.value() == sum && m.value() == best);
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    Counter c;
    AtomicMax m;
    std::vector<std::vector<std::int64_t>> old(4);
    lab::parallel(4, [&](std::size_t id) {
        for (std::size_t i = 0; i < lab::iterations; ++i) {
            old[id].push_back(c.add(1));
            m.update(static_cast<std::int64_t>(id * lab::iterations + i));
            lab::perturb(i);
        }
    });
    std::vector<std::int64_t> values;
    for (auto& row : old) values.insert(values.end(), row.begin(), row.end());
    std::sort(values.begin(), values.end());
    for (std::size_t i = 0; i < values.size(); ++i)
        CHECK(values[i] == static_cast<std::int64_t>(i));
    CHECK(c.value() == static_cast<std::int64_t>(values.size()));
    CHECK(m.value() == static_cast<std::int64_t>(values.size() - 1));
}

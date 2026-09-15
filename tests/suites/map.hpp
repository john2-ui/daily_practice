/** @file map.hpp
 * @brief map 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    IntMap m(4);
    CHECK(!m.find(1));
    m.put(1, 2);
    CHECK(m.find(1) == 2);
    m.put(1, 3);
    CHECK(m.find(1) == 3);
    CHECK(m.erase(1));
    CHECK(!m.find(1));
    CHECK(!m.erase(1));
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    THROWS(IntMap(0), std::invalid_argument);
    IntMap m(1);
    for (int k : {std::numeric_limits<int>::min(), -1, 0, std::numeric_limits<int>::max()}) {
        m.put(k, k);
        CHECK(m.find(k) == k);
        CHECK(m.erase(k));
    }
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    IntMap m(1);
    std::map<int, int> expected;
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        int k = static_cast<int>(rng() % 32) - 16;
        auto op = rng() % 3;
        if (op == 0) {
            int value = static_cast<int>(rng() % 1000);
            m.put(k, value);
            expected[k] = value;
        } else if (op == 1)
            CHECK(m.erase(k) == (expected.erase(k) != 0));
        else {
            auto v = m.find(k);
            auto it = expected.find(k);
            CHECK((it == expected.end()) == !v);
            if (v) CHECK(*v == it->second);
        }
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    IntMap m(4);
    lab::parallel(4, [&](std::size_t id) {
        for (std::size_t i = 0; i < lab::iterations; ++i) {
            int key = static_cast<int>(id * 32 + i % 32);
            m.put(key, static_cast<int>(i));
            CHECK(m.find(key) == static_cast<int>(i));
            if (i % 3 == 0) CHECK(m.erase(key));
            m.put(-1, static_cast<int>(id));
            auto shared = m.find(-1);
            CHECK(shared && *shared >= 0 && *shared < 4);
            lab::perturb(i);
        }
    });
}

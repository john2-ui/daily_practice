/** @file rcu_map.hpp
 * @brief rcu_map 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    RcuMap m(4, 1);
    CHECK(!m.find(0, 1));
    m.put(1, 2);
    CHECK(m.find(0, 1) == 2);
    m.put(1, 3);
    CHECK(m.find(0, 1) == 3);
    CHECK(m.erase(1));
    CHECK(!m.find(0, 1));
    CHECK(!m.erase(1));
    m.collect();
    CHECK(m.pending() == 0);
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    THROWS(RcuMap(0, 1), std::invalid_argument);
    THROWS(RcuMap(3, 1), std::invalid_argument);
    THROWS(RcuMap(1, 0), std::invalid_argument);
    RcuMap m(1, 1);
    THROWS(m.find(1, 0), std::out_of_range);
    m.put(-1, 7);
    bool called = false;
    CHECK(!m.with_value(0, 5, [&](const int&) { called = true; }));
    CHECK(!called);
    THROWS(m.with_value(0, -1, [](const int&) { throw std::runtime_error("callback"); }),
           std::runtime_error);
    m.put(-1, 8);
    m.collect();
    CHECK(m.pending() == 0);
    CHECK(m.find(0, -1) == 8);
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    RcuMap m(1, 1);
    std::map<int, int> expected;
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        int k = static_cast<int>(rng() % 32) - 16;
        switch (rng() % 3) {
            case 0: {
                int v = static_cast<int>(rng() % 1000);
                m.put(k, v);
                expected[k] = v;
                break;
            }
            case 1:
                CHECK(m.erase(k) == (expected.erase(k) != 0));
                break;
            default: {
                auto result = m.find(0, k);
                auto it = expected.find(k);
                CHECK((it == expected.end()) == !result);
                if (result) CHECK(*result == it->second);
            }
        }
        m.collect();
        CHECK(m.pending() == 0);
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    // 暂停旧快照读者，强制写者每次 collect，检查回收与 callback 生命周期。
    {
        RcuMap m(1, 1);
        m.put(1, 7);
        m.collect();
        std::atomic<int> phase{0};
        lab::parallel(2, [&](std::size_t id) {
            if (id == 0) {
                CHECK(m.with_value(0, 1, [&](const int& v) {
                    CHECK(v == 7);
                    phase = 1;
                    while (phase != 2) std::this_thread::yield();
                    CHECK(v == 7);
                }));
                phase = 3;
            } else {
                while (phase != 1) std::this_thread::yield();
                for (std::size_t i = 0; i < lab::iterations; ++i) {
                    m.put(1, static_cast<int>(i));
                    m.collect();
                }
                CHECK(m.pending() > 0);
                phase = 2;
                while (phase != 3) std::this_thread::yield();
                m.collect();
                CHECK(m.pending() == 0);
            }
        });
    }
    RcuMap m(1, 4);
    lab::parallel(5, [&](std::size_t id) {
        for (std::size_t i = 0; i < lab::iterations; ++i) {
            if (id == 4) {
                m.put(0, static_cast<int>(i));
                if (i % 3 == 0) m.erase(0);
                m.collect();
            } else {
                auto v = m.find(id, 0);
                if (v) CHECK(*v >= 0 && *v < static_cast<int>(lab::iterations));
            }
            lab::perturb(i);
        }
    });
    m.collect();
    CHECK(m.pending() == 0);
}

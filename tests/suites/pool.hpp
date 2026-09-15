/** @file pool.hpp
 * @brief pool 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    IntPool p(2);
    auto a = p.create(7), b = p.create(9);
    CHECK(a && b && a != b && *a == 7 && *b == 9);
    CHECK(!p.create(11));
    p.destroy(a);
    auto c = p.create(13);
    CHECK(c && *c == 13 && *b == 9);
    p.destroy(b);
    p.destroy(c);
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    IntPool empty(0);
    CHECK(!empty.create(1));
    empty.destroy(nullptr);
    IntPool p(1);
    for (int i = 0; i < 1000; ++i) {
        auto value = p.create(i);
        CHECK(value && *value == i);
        CHECK(!p.create(0));
        p.destroy(value);
    }
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    IntPool p(16);
    std::vector<std::pair<int*, int>> live;
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        if (live.empty() || rng() % 2) {
            int value = static_cast<int>(rng() % 1000);
            auto ptr = p.create(value);
            CHECK((ptr != nullptr) == (live.size() < 16));
            if (ptr) {
                for (auto x : live) CHECK(x.first != ptr);
                live.push_back({ptr, value});
            }
        } else {
            auto k = rng() % live.size();
            p.destroy(live[k].first);
            live.erase(live.begin() + static_cast<std::ptrdiff_t>(k));
        }
        for (auto x : live) CHECK(*x.first == x.second);
    }
    for (auto x : live) p.destroy(x.first);
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    IntPool p(64);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        std::vector<int*> live;
        for (int j = 0; j < 64; ++j) {
            auto ptr = p.create(j);
            CHECK(ptr && *ptr == j);
            live.push_back(ptr);
        }
        CHECK(!p.create(0));
        for (auto ptr : live) p.destroy(ptr);
    }
}

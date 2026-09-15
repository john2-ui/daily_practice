/** @file snapshot.hpp
 * @brief snapshot 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    VersionedSnapshot s;
    CHECK(s.load() == std::make_pair(0, 0));
    s.store(17);
    CHECK(s.load() == std::make_pair(17, -17));
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    VersionedSnapshot s;
    for (int value : {-1000000, 0, 1000000}) {
        s.store(value);
        CHECK(s.load() == std::make_pair(value, -value));
    }
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    VersionedSnapshot s;
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        int v = static_cast<int>(rng() % 2000001) - 1000000;
        s.store(v);
        CHECK(s.load() == std::make_pair(v, -v));
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    VersionedSnapshot s;
    lab::parallel(5, [&](std::size_t id) {
        for (std::size_t i = 0; i < lab::iterations; ++i) {
            if (id == 0)
                s.store(static_cast<int>(i % 1000000));
            else {
                auto pair = s.load();
                CHECK(pair.first == -pair.second);
                CHECK(pair.first >= 0 && pair.first < 1000000);
            }
            lab::perturb(i);
        }
    });
}

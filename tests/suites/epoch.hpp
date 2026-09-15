/** @file epoch.hpp
 * @brief epoch 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    int freed = 0;
    EpochDomain d(2);
    d.retire([&] { ++freed; });
    CHECK(d.pending() == 1);
    CHECK(d.collect() == 1);
    CHECK(freed == 1 && d.pending() == 0);
    CHECK(d.collect() == 0);
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    THROWS(EpochDomain(0), std::invalid_argument);
    int freed = 0;
    {
        EpochDomain d(2);
        THROWS(d.enter(2), std::out_of_range);
        THROWS(d.leave(2), std::out_of_range);
        d.enter(0);
        d.retire([&] { ++freed; });
        d.enter(1);
        CHECK(d.collect() == 0);
        CHECK(freed == 0 && d.pending() == 1);
        d.leave(0);
        CHECK(d.collect() == 1);
        CHECK(freed == 1);
        d.retire([&] { ++freed; });
        CHECK(d.collect() == 0);
        d.leave(1);
    }
    CHECK(freed == 2);
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    EpochDomain d(4);
    std::array<std::uint64_t, 4> active{};
    std::uint64_t epoch = 1;
    std::vector<std::pair<std::uint64_t, int>> retired;
    std::set<int> freed, expected;
    std::mt19937_64 rng(lab::seed);
    int serial = 0;
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        auto slot = rng() % 4;
        switch (rng() % 3) {
            case 0:
                if (active[slot]) {
                    d.leave(slot);
                    active[slot] = 0;
                } else {
                    d.enter(slot);
                    active[slot] = epoch;
                }
                break;
            case 1: {
                int id = serial++;
                retired.push_back({epoch++, id});
                d.retire([&, id] { CHECK(freed.insert(id).second); });
                break;
            }
            default: {
                auto minimum = std::numeric_limits<std::uint64_t>::max();
                for (auto e : active)
                    if (e) minimum = std::min(minimum, e);
                std::size_t n = 0;
                for (auto it = retired.begin(); it != retired.end();) {
                    if (it->first < minimum) {
                        expected.insert(it->second);
                        it = retired.erase(it);
                        ++n;
                    } else
                        ++it;
                }
                CHECK(d.collect() == n);
                CHECK(freed == expected);
                CHECK(d.pending() == retired.size());
            }
        }
    }
    for (std::size_t i = 0; i < 4; ++i)
        if (active[i]) d.leave(i);
    d.collect();
    CHECK(freed.size() == static_cast<std::size_t>(serial));
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    EpochDomain d(1);
    std::atomic<int> phase{0};
    std::atomic<int> freed{0};
    lab::parallel(2, [&](std::size_t id) {
        if (id == 0) {
            d.enter(0);
            phase.store(1);
            while (phase.load() != 2) std::this_thread::yield();
            CHECK(freed == 0);
            d.leave(0);
            phase.store(3);
        } else {
            while (phase.load() != 1) std::this_thread::yield();
            for (std::size_t i = 0; i < lab::iterations; ++i) {
                d.retire([&] { ++freed; });
                CHECK(d.collect() == 0);
            }
            CHECK(d.pending() == lab::iterations);
            phase.store(2);
            while (phase.load() != 3) std::this_thread::yield();
            CHECK(d.collect() == lab::iterations);
        }
    });
    CHECK(freed == static_cast<int>(lab::iterations));
}

/** @file publication.hpp
 * @brief publication 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    Mailbox box;
    CHECK(!box.try_read());
    box.publish({7, -7});
    auto result = box.try_read();
    CHECK(result && result->value == 7 && result->checksum == -7);
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    for (int value : {0, -1000, 1000}) {
        Mailbox box;
        box.publish({value, -value});
        for (int j = 0; j < 20; ++j) {
            auto r = box.try_read();
            CHECK(r && r->value == value && r->checksum == -value);
        }
    }
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        Mailbox box;
        int v = static_cast<int>(rng() % 200000) - 100000;
        CHECK(!box.try_read());
        box.publish({v, -v});
        auto r = box.try_read();
        CHECK(r && r->value == v && r->checksum == -v);
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    for (std::size_t i = 0; i < std::min<std::size_t>(lab::iterations, 200); ++i) {
        Mailbox box;
        const int value = static_cast<int>(i) + 1;
        lab::parallel(2, [&](std::size_t id) {
            if (id == 0) {
                lab::perturb(i);
                box.publish({value, -value});
            } else {
                std::optional<Payload> r;
                while (!(r = box.try_read())) std::this_thread::yield();
                CHECK(r->value == value && r->checksum == -value);
            }
        });
    }
}

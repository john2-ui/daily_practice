/** @file result.hpp
 * @brief result 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    SharedResult r;
    r.set_value(7);
    CHECK(r.get() == 7);
    CHECK(r.get() == 7);
    THROWS(r.set_value(8), std::logic_error);
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    SharedResult pending;
    auto waiter = std::async(std::launch::async, [&] { return pending.get(); });
    CHECK(waiter.wait_for(std::chrono::milliseconds(20)) == std::future_status::timeout);
    pending.set_value(37);
    CHECK(waiter.get() == 37);
    SharedResult r;
    THROWS(r.set_exception(nullptr), std::invalid_argument);
    r.set_exception(std::make_exception_ptr(std::runtime_error("error")));
    THROWS(r.get(), std::runtime_error);
    THROWS(r.get(), std::runtime_error);
    THROWS(r.set_value(1), std::logic_error);
    THROWS(r.set_exception(std::make_exception_ptr(std::runtime_error("again"))), std::logic_error);
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        SharedResult r;
        if (rng() % 2) {
            int v = static_cast<int>(rng() % 1000);
            r.set_value(v);
            CHECK(r.get() == v);
        } else {
            r.set_exception(std::make_exception_ptr(std::out_of_range("model")));
            THROWS(r.get(), std::out_of_range);
        }
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    for (std::size_t run = 0; run < std::min<std::size_t>(lab::iterations, 100); ++run) {
        SharedResult r;
        std::atomic<int> winners{0};
        lab::parallel(6, [&](std::size_t id) {
            if (id < 2) {
                try {
                    r.set_value(static_cast<int>(id));
                    ++winners;
                } catch (const std::logic_error&) {
                }
            } else {
                auto v = r.get();
                CHECK(v == 0 || v == 1);
                CHECK(r.get() == v);
            }
        });
        CHECK(winners == 1);
    }
}

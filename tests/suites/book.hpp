/** @file book.hpp
 * @brief book 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    OrderBook b;
    CHECK(!b.best_bid() && !b.best_ask());
    b.set_level(true, 100, 3);
    b.set_level(true, 101, 5);
    b.set_level(false, 103, 7);
    auto bid = b.best_bid(), ask = b.best_ask();
    CHECK(bid && bid->price_ticks == 101 && bid->quantity == 5);
    CHECK(ask && ask->price_ticks == 103 && ask->quantity == 7);
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    OrderBook b;
    THROWS(b.set_level(true, 0, 1), std::invalid_argument);
    b.set_level(true, 7, 3);
    b.set_level(true, 7, 9);
    CHECK(b.best_bid()->quantity == 9);
    b.set_level(true, 7, 0);
    CHECK(!b.best_bid());
    b.set_level(false, 7, 0);
    CHECK(!b.best_ask());
    b.set_level(true, 10, std::numeric_limits<std::uint64_t>::max());
    b.set_level(false, 9, 2);
    CHECK(b.best_bid()->price_ticks == 10 && b.best_ask()->price_ticks == 9);
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    OrderBook b;
    std::map<std::uint32_t, std::uint64_t> bids, asks;
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        bool bid = rng() % 2;
        auto price = static_cast<std::uint32_t>(1 + rng() % 100);
        auto quantity = rng() % 8;
        auto& side = bid ? bids : asks;
        if (quantity)
            side[price] = quantity;
        else
            side.erase(price);
        b.set_level(bid, price, quantity);
        auto actual_bid = b.best_bid(), actual_ask = b.best_ask();
        CHECK(static_cast<bool>(actual_bid) == !bids.empty());
        CHECK(static_cast<bool>(actual_ask) == !asks.empty());
        if (actual_bid)
            CHECK(actual_bid->price_ticks == bids.rbegin()->first &&
                  actual_bid->quantity == bids.rbegin()->second);
        if (actual_ask)
            CHECK(actual_ask->price_ticks == asks.begin()->first &&
                  actual_ask->quantity == asks.begin()->second);
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    OrderBook b;
    for (std::size_t i = 1; i <= lab::iterations; ++i) {
        b.set_level(true, static_cast<std::uint32_t>(i), i);
        b.set_level(false, static_cast<std::uint32_t>(i), i);
    }
    for (std::size_t i = lab::iterations; i > 0; --i) {
        CHECK(b.best_bid()->price_ticks == i);
        b.set_level(true, static_cast<std::uint32_t>(i), 0);
    }
    CHECK(!b.best_bid());
    for (std::size_t i = 1; i <= lab::iterations; ++i) {
        CHECK(b.best_ask()->price_ticks == i);
        b.set_level(false, static_cast<std::uint32_t>(i), 0);
    }
    CHECK(!b.best_ask());
}

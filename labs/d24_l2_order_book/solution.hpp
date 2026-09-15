/**
 * @file solution.hpp
 * @brief D24 单所有者 L2 订单簿：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
struct Level {
    std::uint32_t price_ticks{};  ///< 正整数价格档。
    std::uint64_t quantity{};     ///< 该价位聚合数量，存活档必须大于零。
};
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class OrderBook {
   public:
    /** @brief 覆盖或删除一侧价格档
     * @param is_bid true 为买侧，false 为卖侧
     * @param price_ticks 正整数价格档
     * @param quantity 绝对数量，0 删除
     */
    void set_level(bool is_bid, std::uint32_t price_ticks, std::uint64_t quantity) {
        (void)is_bid;
        (void)price_ticks;
        (void)quantity;
        lab::todo();
    }
    /** @brief 返回最高买价档副本
     * @return 无买档为 nullopt
     */
    std::optional<Level> best_bid() const {
        lab::todo();
    }
    /** @brief 返回最低卖价档副本
     * @return 无卖档为 nullopt
     */
    std::optional<Level> best_ask() const {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

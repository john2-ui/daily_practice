/**
 * @file solution.hpp
 * @brief D21 可取消定时器最小堆：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class TimerHeap {
   public:
    /** @brief 插入或替换定时器
     * @param timer_id 唯一逻辑 id
     * @param deadline_ms 到期逻辑毫秒
     */
    void add(std::uint64_t timer_id, std::uint64_t deadline_ms) {
        (void)timer_id;
        (void)deadline_ms;
        lab::todo();
    }
    /** @brief 取消尚存定时器
     * @param timer_id 待取消 id
     * @return 存在为 true
     */
    bool cancel(std::uint64_t timer_id) {
        (void)timer_id;
        lab::todo();
    }
    /** @brief 按到期时间与 id 取出已到期项
     * @param now_ms 当前逻辑毫秒
     * @return 已移除的有序 id 列表
     */
    std::vector<std::uint64_t> pop_due(std::uint64_t now_ms) {
        (void)now_ms;
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

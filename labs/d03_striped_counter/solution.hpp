/**
 * @file solution.hpp
 * @brief D03 分片计数与 false sharing：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class StripedCounter {
   public:
    /** @brief 增加调用线程拥有的槽
     * @param slot_id 0..3，超界抛 out_of_range
     * @param delta 非负增量
     */
    void add(std::size_t slot_id, std::uint64_t delta) {
        (void)slot_id;
        (void)delta;
        lab::todo();
    }
    /** @brief 逐槽统计，不承诺一致瞬间快照
     * @return 所有槽当前读数之和
     */
    std::uint64_t sum() const {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

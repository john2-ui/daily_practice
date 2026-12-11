/**
 * @file solution.hpp
 * @brief D03 分片计数与 false sharing：手写实现区。
 */
#pragma once
#include <stdexcept>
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
        if (slot_id > 3) throw std::out_of_range("slot_id must be in [0, 3]");
        slots_[slot_id].value.fetch_add(delta, std::memory_order_release);
    }
    /** @brief 逐槽统计，不承诺一致瞬间快照
     * @return 所有槽当前读数之和
     */
    std::uint64_t sum() const {
        return slots_[0].value.load(std::memory_order_acquire) +
               slots_[1].value.load(std::memory_order_acquire) +
               slots_[2].value.load(std::memory_order_acquire) +
               slots_[3].value.load(std::memory_order_acquire);
    }

   private:
   struct alignas(64) PaddedAtomic {
        std::atomic<std::uint64_t> value{};
        char padding[64 - sizeof(std::atomic<std::uint64_t>)];  ///< 填充，避免 false sharing
    };
    std::array<PaddedAtomic, 4> slots_{};  ///< 分片槽
};
}  // namespace daily

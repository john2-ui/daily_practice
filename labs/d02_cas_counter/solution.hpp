/**
 * @file solution.hpp
 * @brief D02 CAS 计数器与原子最大值：手写实现区。
 */
#pragma once
#include <atomic>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Counter {
   public:
    /** @brief 原子增加并返回旧值
     * @param delta 非负增量
     * @return 更新前的值
     */
    std::int64_t add(std::int64_t delta) {
        while (true) {
            std::int64_t old_value = this->value();
            if (value_.compare_exchange_strong(old_value, old_value + delta,
                                               std::memory_order_release)) {
                return old_value;
            }
        }
        return 0;  // unreachable
    }
    /** @brief 读取当前计数
     * @return 当前值
     */
    std::int64_t value() const {
        return value_.load(std::memory_order_acquire);
    }

   private:
    std::atomic<std::int64_t> value_{0};  ///< 当前计数
};
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class AtomicMax {
   public:
    /** @brief 原子更新最大值
     * @param value 候选值
     */
    void update(std::int64_t value) {
        std::int64_t old_value = this->value();
        value_.compare_exchange_strong(old_value, std::max(value, old_value),
                                       std::memory_order_release);
    }
    /** @brief 读取已观察的最大值
     * @return 初始值为 INT64_MIN
     */
    std::int64_t value() const {
        return value_.load(std::memory_order_acquire);
    }

   private:
    std::atomic<std::int64_t> value_{INT64_MIN};  ///< 已观察的最大值
};
}  // namespace daily

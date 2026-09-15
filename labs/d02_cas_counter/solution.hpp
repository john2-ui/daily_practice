/**
 * @file solution.hpp
 * @brief D02 CAS 计数器与原子最大值：手写实现区。
 */
#pragma once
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
        (void)delta;
        lab::todo();
    }
    /** @brief 读取当前计数
     * @return 当前值
     */
    std::int64_t value() const {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class AtomicMax {
   public:
    /** @brief 原子更新最大值
     * @param value 候选值
     */
    void update(std::int64_t value) {
        (void)value;
        lab::todo();
    }
    /** @brief 读取已观察的最大值
     * @return 初始值为 INT64_MIN
     */
    std::int64_t value() const {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

/**
 * @file solution.hpp
 * @brief D12 有界 MPMC sequence-cell 队列：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class IntQueue {
   public:
    /** @brief 初始化有界队列
     * @param capacity 容量，合法性见契约
     */
    explicit IntQueue(std::size_t capacity) {
        (void)capacity;
        lab::todo();
    }
    /** @brief 立即尝试放入元素
     * @param value 待入队值
     * @return 成功为 true，失败不入队
     */
    bool try_push(int value) {
        (void)value;
        lab::todo();
    }
    /** @brief 立即尝试取出元素
     * @return 成功为值，未能取得为 nullopt
     */
    std::optional<int> try_pop() {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

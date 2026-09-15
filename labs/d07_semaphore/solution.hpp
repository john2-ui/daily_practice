/**
 * @file solution.hpp
 * @brief D07 计数信号量：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Semaphore {
   public:
    /** @brief 初始化许可数
     * @param permits 非负，负数抛 invalid_argument
     */
    explicit Semaphore(int permits) {
        (void)permits;
        lab::todo();
    }
    /** @brief 等待并消费一个许可
     */
    void acquire() {
        lab::todo();
    }
    /** @brief 立即尝试消费许可
     * @return 成功消费为 true
     */
    bool try_acquire() {
        lab::todo();
    }
    /** @brief 增加一个许可并通知等待者
     */
    void release() {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

/**
 * @file solution.hpp
 * @brief D22 异步日志与可观测关闭：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class AsyncLogger {
   public:
    /** @brief 启动有界异步消费者
     * @param capacity 正队列容量
     * @param sink 非抛异常、非重入输出函数
     */
    AsyncLogger(std::size_t capacity, std::function<void(int)> sink) {
        (void)capacity;
        (void)sink;
        lab::todo();
    }
    /** @brief 等待空间并提交日志
     * @param value 整数日志序号
     * @return 接受 true，关闭 false
     */
    bool log(int value) {
        (void)value;
        lab::todo();
    }
    /** @brief 停止接受、排空并等待后台线程退出
     */
    void close() {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

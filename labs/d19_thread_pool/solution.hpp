/**
 * @file solution.hpp
 * @brief D19 固定线程池与 Drain Shutdown：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class ThreadPool {
   public:
    /** @brief 启动固定 worker
     * @param worker_count 正数量
     */
    explicit ThreadPool(std::size_t worker_count) {
        (void)worker_count;
        lab::todo();
    }
    /** @brief 提交可抛异常的任务
     * @param task 可调用对象
     * @return 结果或异常的 future
     */
    std::future<int> submit(std::function<int()> task) {
        (void)task;
        lab::todo();
    }
    /** @brief 停止接受新任务，排空并 join
     */
    void shutdown() {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

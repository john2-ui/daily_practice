/**
 * @file solution.hpp
 * @brief D07 计数信号量：手写实现区。
 */
#pragma once
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <stdexcept>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Semaphore {
   public:
    /** @brief 初始化许可数
     * @param permits 非负，负数抛 invalid_argument
     */
    explicit Semaphore(int permits) : permits_((permits)) {
        if (permits < 0) {
            throw std::invalid_argument("permits should >= 0");
        }
    }
    /** @brief 等待并消费一个许可
     */
    void acquire() {
        std::unique_lock<std::mutex> lk(mtx_);
        cv_.wait(lk, [this] { return permits_ > 0; });
        permits_--;
    }
    /** @brief 立即尝试消费许可
     * @return 成功消费为 true
     */
    bool try_acquire() {
        std::unique_lock<std::mutex> lk(mtx_);
        if (permits_ > 0) {
            permits_--;
            return true;
        }
        return false;
    }
    /** @brief 增加一个许可并通知等待者
     */
    void release() {
        std::unique_lock<std::mutex> lk(mtx_);
        permits_++;
        cv_.notify_one();
    }

   private:
    int permits_;
    std::mutex mtx_;
    std::condition_variable cv_;
};
}  // namespace daily

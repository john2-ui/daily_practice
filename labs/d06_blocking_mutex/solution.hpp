/**
 * @file solution.hpp
 * @brief D06 条件变量互斥锁与等待协议：手写实现区。
 */
#pragma once
#include <atomic>
#include <mutex>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Lock {
   public:
    /** @brief 获取独占所有权
     */
    void lock() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return !held_; });
        held_ = true;
    }
    /** @brief 由当前持有者释放独占所有权
     */
    void unlock() {
        std::unique_lock<std::mutex> lk(mutex_);
        held_ = false;
        lk.unlock();
        cv_.notify_one();
    }

   private:
    std::condition_variable cv_;
    std::mutex mutex_;
    bool held_{false};
};
}  // namespace daily

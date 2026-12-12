/**
 * @file solution.hpp
 * @brief D04 TTAS 自旋锁：手写实现区。
 */
#pragma once
#include <atomic>
#include <thread>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Lock {
   public:
    /** @brief 获取独占所有权
     */
    void lock() {
        while (true) {
            if (!locked_.load(std::memory_order_acquire)) {
                bool expected = false;
                if (locked_.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) {
                    return;
                }
            } else {
                // 自旋等待，避免忙等
                std::this_thread::yield();
            }
        }
    }
    /** @brief 由当前持有者释放独占所有权
     */
    void unlock() {
        locked_.store(false, std::memory_order_release);
    }

   private:
    std::atomic<bool> locked_{false};  ///< 锁状态，true 表示已被持有
};
}  // namespace daily

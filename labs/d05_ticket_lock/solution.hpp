/**
 * @file solution.hpp
 * @brief D05 Ticket 公平锁：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

#if defined(__x86_64__)
#include <immintrin.h>
#endif

inline void cpu_relax() noexcept {
#if defined(__x86_64__)
    _mm_pause();
#elif defined(__aarch64__)
    __asm__ volatile("yield");
#else
    std::this_thread::yield();
#endif
}

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Lock {
   public:
    /** @brief 获取独占所有权
     */
    void lock() {
        // 取号
        uint64_t ticket = next_ticket_.fetch_add(1, std::memory_order_relaxed);
        // 等待轮到自己
        while (now_ticket_.load(std::memory_order_acquire) != ticket) {
            // std::this_thread::yield();
            cpu_relax();
        }
    }
    /** @brief 由当前持有者释放独占所有权
     */
    void unlock() {
        uint64_t old_ticket = now_ticket_.load(std::memory_order_acquire);
        now_ticket_.store(old_ticket + 1, std::memory_order_release);
    }

   private:
    alignas(64) std::atomic<uint64_t> next_ticket_{0};  // 下一个服务号
    alignas(64) std::atomic<uint64_t> now_ticket_{0};   // 当前服务号
};
}  // namespace daily

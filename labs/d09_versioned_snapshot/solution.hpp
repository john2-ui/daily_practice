/**
 * @file solution.hpp
 * @brief D09 C++ 合法的版本快照：手写实现区。
 */
#pragma once
#include <atomic>
#include <cstdint>
#include <thread>
#include <utility>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class VersionedSnapshot {
   public:
    /** @brief 由单写者发布逻辑一致数据对
     * @param value 有限范围整数
     */
    void store(int value) {
        uint64_t old_ver = version_.load(std::memory_order_acquire);
        version_.store(old_ver + 1, std::memory_order_release);
        x_.store(value, std::memory_order_release);
        y_.store(-value, std::memory_order_release);
        version_.store(old_ver + 2, std::memory_order_release);
    }
    /** @brief 读取同一版本的两个字段
     * @return {value, -value}
     */
    std::pair<int, int> load() const {
        while (true) {
            if (uint64_t old_v = version_.load(std::memory_order_acquire); old_v % 2 == 0) {
                int x = x_.load(std::memory_order_acquire);
                int y = y_.load(std::memory_order_acquire);
                uint64_t new_v = version_.load(std::memory_order_acquire);
                if (new_v != old_v) {
                    continue;
                }
                return std::make_pair(x, y);
            }
            std::this_thread::yield();
        }
    }

   private:
    std::atomic<std::uint64_t> version_{0};  // 版本号
    std::atomic<int> x_{0};
    std::atomic<int> y_{0};
};
}  // namespace daily

/**
 * @file solution.hpp
 * @brief D14 对齐 Bump Arena：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Arena {
   public:
    /** @brief 申请固定字节容量
     * @param capacity 可为零
     */
    explicit Arena(std::size_t capacity) {
        (void)capacity;
        lab::todo();
    }
    /** @brief 申请对齐区域
     * @param bytes 正字节数
     * @param alignment 1..64 的 2 次幂
     * @return 失败为 nullptr
     */
    std::byte* allocate(std::size_t bytes, std::size_t alignment) {
        (void)bytes;
        (void)alignment;
        lab::todo();
    }
    /** @brief 全部区域失效，重置游标
     */
    void reset() {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

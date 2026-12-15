/**
 * @file solution.hpp
 * @brief D14 对齐 Bump Arena：手写实现区。
 */
#pragma once
#include <memory>
#include <stdexcept>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Arena {
   public:
    /** @brief 申请固定字节容量
     * @param capacity 可为零
     */
    explicit Arena(std::size_t capacity)
        : data_(std::make_unique<std::byte[]>(capacity)), capacity_(capacity) {}
    /** @brief 申请对齐区域
     * @param bytes 正字节数
     * @param alignment 1..64 的 2 次幂
     * @return 失败为 nullptr
     */
    std::byte* allocate(std::size_t bytes, std::size_t alignment) {
        if (bytes == 0 || alignment == 0 || alignment > 64 || (alignment & (alignment - 1))) {
            throw std::invalid_argument("bytes should > 0, alignment must be 1..64 and power of 2");
        }

        // 按当前真实地址计算padding
        const auto base = reinterpret_cast<std::uintptr_t>(data_.get());
        const std::uintptr_t current = base + cursor_;

        const auto align_mask = static_cast<std::uintptr_t>(alignment - 1);
        const std::uintptr_t aligned = (current + align_mask) & ~align_mask;

        const std::size_t padding = static_cast<std::uintptr_t>(aligned - current);

        if (padding > capacity_ - cursor_) {
            return nullptr;
        }
        const std::size_t aligned_cursor = cursor_ + padding;

        if (bytes > capacity_ - aligned_cursor) {
            return nullptr;
        }

        cursor_ = aligned_cursor + bytes;
        return data_.get() + aligned_cursor;
    }
    /** @brief 全部区域失效，重置游标
     */
    void reset() {
        cursor_ = 0;
    }

   private:
    std::unique_ptr<std::byte[]> data_ = nullptr;
    std::size_t capacity_ = 0;
    std::size_t cursor_ = 0;
};
}  // namespace daily

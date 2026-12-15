/**
 * @file solution.hpp
 * @brief D15 固定容量 Int 对象池：手写实现区。
 */
#pragma once
#include <cstddef>
#include <memory>
#include "lab_headers.hpp"

namespace daily {
/** @brief 固定容量 Int 对象池。 */
class IntPool {
   public:
    /** @brief 预分配固定容量
     * @param capacity 槽数，零容量合法
     */
    explicit IntPool(std::size_t capacity)
        : storage_(std::make_unique<int[]>(capacity)),
          free_slots_(std::make_unique<std::size_t[]>(capacity)),
          free_count_(capacity) {
        for (std::size_t i = 0; i < capacity; ++i) {
            free_slots_[i] = i;
        }
    }
    /** @brief 构造或初始化一个槽
     * @param value 初始值
     * @return 池内指针；满时返回 nullptr
     */
    int* create(int value) {
        if (free_count_ == 0) {
            return nullptr;
        }
        const std::size_t index = free_slots_[--free_count_];
        storage_[index] = value;
        return &storage_[index];
    }

    /** @brief 归还有效槽
     * @param value 本池尚未释放的指针，或 nullptr
     */
    void destroy(int* value) {
        if (value == nullptr) {
            return;
        }
        const std::size_t index = static_cast<std::size_t>(value - storage_.get());
        free_slots_[free_count_++] = index;
    }

   private:
    std::unique_ptr<int[]> storage_;
    std::unique_ptr<std::size_t[]> free_slots_;
    std::size_t free_count_;
};
}  // namespace daily

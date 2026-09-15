/**
 * @file solution.hpp
 * @brief D15 固定容量 Int 对象池：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class IntPool {
   public:
    /** @brief 预分配固定容量
     * @param capacity 槽数
     */
    explicit IntPool(std::size_t capacity) {
        (void)capacity;
        lab::todo();
    }
    /** @brief 构造或初始化一个槽
     * @param value 初始值
     * @return 满时 nullptr
     */
    int* create(int value) {
        (void)value;
        lab::todo();
    }
    /** @brief 归还有效槽，nullptr 不做事
     * @param value 本池尚未释放的指针或 nullptr
     */
    void destroy(int* value) {
        (void)value;
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

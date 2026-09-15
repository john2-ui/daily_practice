/**
 * @file solution.hpp
 * @brief D06 条件变量互斥锁与等待协议：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Lock {
   public:
    /** @brief 获取独占所有权
     */
    void lock() {
        lab::todo();
    }
    /** @brief 由当前持有者释放独占所有权
     */
    void unlock() {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

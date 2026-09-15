/**
 * @file solution.hpp
 * @brief D08 可复用 Barrier：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Barrier {
   public:
    /** @brief 固定每轮参与数
     * @param parties 大于零，否则 invalid_argument
     */
    explicit Barrier(std::size_t parties) {
        (void)parties;
        lab::todo();
    }
    /** @brief 到达当前轮并等待所有参与者
     */
    void arrive_and_wait() {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

/**
 * @file solution.hpp
 * @brief D20 一次性 Future 共享状态：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class SharedResult {
   public:
    /** @brief 尝试完成为值
     * @param value 结果值
     */
    void set_value(int value) {
        (void)value;
        lab::todo();
    }
    /** @brief 尝试完成为异常
     * @param error 非空异常指针
     */
    void set_exception(std::exception_ptr error) {
        (void)error;
        lab::todo();
    }
    /** @brief 等待完成，返回值或重抛异常
     * @return 保存的结果
     */
    int get() const {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

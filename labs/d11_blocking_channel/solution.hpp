/**
 * @file solution.hpp
 * @brief D11 有界 Channel 与关闭语义：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Channel {
   public:
    /** @brief 初始化通道
     * @param capacity 正容量
     */
    explicit Channel(std::size_t capacity) {
        (void)capacity;
        lab::todo();
    }
    /** @brief 等待空间或关闭
     * @param value 待发送值
     * @return 入队 true，关闭 false
     */
    bool send(int value) {
        (void)value;
        lab::todo();
    }
    /** @brief 等待数据或关闭
     * @return 收到值，关闭且空为 nullopt
     */
    std::optional<int> receive() {
        lab::todo();
    }
    /** @brief 幂等关闭并唤醒等待线程
     */
    void close() {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

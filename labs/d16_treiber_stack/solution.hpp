/**
 * @file solution.hpp
 * @brief D16 Treiber 栈：推迟回收：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
struct Node {
    int value{};   ///< 发布后只读的值。
    Node* next{};  ///< push 成功后直到全部线程结束前保持不变。
};
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Stack {
   public:
    /** @brief 把独占未发布节点推入栈
     * @param node 非空，生命周期覆盖全部线程
     */
    void push(Node* node) {
        (void)node;
        lab::todo();
    }
    /** @brief 尝试取出栈顶
     * @return 空时 nullptr；调用者暂时不得复用节点
     */
    Node* pop() {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

/**
 * @file solution.hpp
 * @brief D11 有界 Channel 与关闭语义：手写实现区。
 */
#pragma once
#include <cstddef>
#include <mutex>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Channel {
   public:
    /** @brief 初始化通道
     * @param capacity 正容量；非法时抛 std::invalid_argument
     */
    explicit Channel(std::size_t capacity) : capacity_(capacity) {
        if (capacity == 0) {
            throw std::invalid_argument("capacity must be > 0");
        }
    }

    /** @brief 等待空间或关闭
     * @param value 待发送值
     * @return 入队 true，通道关闭 false；失败不修改通道状态
     */
    bool send(int value) {
        std::unique_lock<std::mutex> lk(mtx_);
        not_full_.wait(lk, [this] { return queue_.size() < capacity_ || closed_; });
        if (closed_) {
            return false;
        }
        queue_.push(value);
        not_empty_.notify_one();
        return true;
    }

    /** @brief 等待数据或关闭
     * @return 收到值；关闭且已排空时为 nullopt
     */
    std::optional<int> receive() {
        std::unique_lock<std::mutex> lk(mtx_);
        not_empty_.wait(lk, [this] { return !queue_.empty() || closed_; });
        if (queue_.empty()) {
            return std::nullopt;
        }
        int value = queue_.front();
        queue_.pop();
        not_full_.notify_one();
        return value;
    }

    /** @brief 幂等关闭并唤醒两端等待线程
     */
    void close() {
        std::lock_guard<std::mutex> lk(mtx_);
        closed_ = true;
        not_empty_.notify_all();
        not_full_.notify_all();
    }

   private:
    std::size_t capacity_;
    std::queue<int> queue_;
    bool closed_{false};
    std::mutex mtx_;
    std::condition_variable not_empty_;
    std::condition_variable not_full_;
};
}  // namespace daily

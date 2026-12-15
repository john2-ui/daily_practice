/**
 * @file solution.hpp
 * @brief D10 有界 SPSC 环形队列：手写实现区。
 */
#pragma once
#include <atomic>
#include <stdexcept>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class IntQueue {
   public:
    /** @brief 初始化有界队列
     * @param capacity 容量，合法性见契约
     */
    explicit IntQueue(std::size_t capacity) : capacity_(capacity) {
        if (capacity <= 0) {
            throw std::invalid_argument("capacity should >= 1");
        }
        payload_ = new int[capacity];
    }

    // 默认拷贝构造函数需要delete

    /** @brief 立即尝试放入元素
     * @param value 待入队值
     * @return 成功为 true，失败不入队
     */
    bool try_push(int value) {
        uint64_t write = head_.load(std::memory_order_acquire);
        uint64_t read = tail_.load(std::memory_order_acquire);
        if (write - read == capacity_) {  // 判断为满
            return false;
        }
        payload_[write % capacity_] = value;
        head_.store(write + 1, std::memory_order_release);
        return true;
    }
    /** @brief 立即尝试取出元素
     * @return 成功为值，未能取得为 nullopt
     */
    std::optional<int> try_pop() {
        uint64_t write = head_.load(std::memory_order_acquire);
        uint64_t read = tail_.load(std::memory_order_acquire);
        if (write == read) {  // 判断为空
            return std::nullopt;
        }
        int read_v = payload_[read % capacity_];
        tail_.store(read + 1, std::memory_order_release);
        return read_v;
    }

    ~IntQueue() {
        delete[] payload_;
    }

   private:
    int* payload_;
    std::size_t capacity_;
    std::atomic<uint64_t> head_{0};
    std::atomic<uint64_t> tail_{0};
};
}  // namespace daily

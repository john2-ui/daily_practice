/**
 * @file solution.hpp
 * @brief D12 有界 MPMC sequence-cell 队列：手写实现区。
 */
#pragma once
#include <atomic>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class IntQueue {
   public:
    /** @brief 初始化有界队列
     * @param capacity 容量，合法性见契约
     */
    explicit IntQueue(std::size_t capacity) : capacity_(capacity) {
        if (capacity < 2 || (capacity & (capacity - 1)) != 0) {
            throw std::invalid_argument("capacity must be >= 2 and power of 2");
        }
        mask_ = capacity - 1;
        cells_ = std::make_unique<Cell[]>(capacity_);
        for (std::size_t i = 0; i < capacity_; i++) {
            cells_[i].seq.store(i, std::memory_order_relaxed);
        }
    }
    /** @brief 立即尝试放入元素
     * @param value 待入队值
     * @return 成功为 true，失败不入队
     */
    bool try_push(int value) {
        std::size_t pos = enqueue_pos_.load(std::memory_order_relaxed);
        while (true) {
            Cell& cell = cells_[pos & mask_];
            std::size_t seq = cell.seq.load(std::memory_order_acquire);
            const std::intptr_t diff =
                static_cast<std::intptr_t>(seq) - static_cast<std::intptr_t>(pos);
            if (diff < 0) {
                // 槽尚未被消费者释放
                return false;
            }
            if (diff > 0) {
                // 这个槽已经被其他生产者占用
                pos = enqueue_pos_.load(std::memory_order_relaxed);
                continue;
            }

            // diff == 0，尝试抢占位置
            if (enqueue_pos_.compare_exchange_weak(
                    pos, pos + 1, std::memory_order_relaxed,
                    std::
                        memory_order_relaxed)) {  // 这里使用comapre_exchange_weak是因为允许抢占失败
                cell.value = value;
                cell.seq.store(pos + 1, std::memory_order_release);
                return true;
            }
        }
    }
    /** @brief 立即尝试取出元素
     * @return 成功为值，未能取得为 nullopt
     */
    std::optional<int> try_pop() {
        std::size_t pos = dequeue_pos_.load(std::memory_order_relaxed);
        while (true) {
            Cell& cell = cells_[pos & mask_];
            const std::size_t seq = cell.seq.load(std::memory_order_acquire);
            const std::intptr_t diff =
                static_cast<std::intptr_t>(seq) - static_cast<std::intptr_t>(pos + 1);
            if (diff < 0) {
                // 槽尚未被生产者填充
                return std::nullopt;
            }
            if (diff > 0) {
                // 这个槽已经被其他消费者占用
                pos = dequeue_pos_.load(std::memory_order_relaxed);
                continue;
            }

            if (dequeue_pos_.compare_exchange_weak(pos, pos + 1, std::memory_order_relaxed,
                                                   std::memory_order_relaxed)) {
                const int value = cell.value;
                // 这里把seq设置为pos+capacity_，表示这个槽已经被消费者占用，留给下一轮生产者使用
                cell.seq.store(pos + capacity_, std::memory_order_release);
                return value;
            }
        }
    }

   private:
    struct Cell {
        std::atomic<std::size_t> seq;
        int value;

        Cell() : seq(0), value(0) {}
    };
    std::size_t capacity_{0};
    std::size_t mask_{0};
    std::unique_ptr<Cell[]> cells_;
    std::atomic<std::size_t> enqueue_pos_{0};
    std::atomic<std::size_t> dequeue_pos_{0};
};
}  // namespace daily

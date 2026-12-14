/**
 * @file solution.hpp
 * @brief D08 可复用 Barrier：手写实现区。
 */
#pragma once
#include <condition_variable>
#include <stdexcept>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Barrier {
   public:
    /** @brief 固定每轮参与数
     * @param parties 大于零，否则 invalid_argument
     */
    explicit Barrier(std::size_t parties) : parties_(parties) {
        if (parties == 0) {
            throw std::invalid_argument("parties should > 0");
        }
    }
    /** @brief 到达当前轮并等待所有参与者
     */
    void arrive_and_wait() {
        std::unique_lock<std::mutex> lk(mtx_);
        const std::size_t generation = generation_;
        if (++arrived_ == parties_) {
            arrived_ = 0;
            generation_++;
            cv_.notify_all();
        } else {
            cv_.wait(lk, [this, generation] { return generation_ != generation; });
        }
    }

   private:
    std::size_t parties_;
    std::size_t arrived_ = 0;
    std::size_t generation_ = 0;
    std::condition_variable cv_;
    std::mutex mtx_;
};
}  // namespace daily

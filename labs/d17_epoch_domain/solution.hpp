/**
 * @file solution.hpp
 * @brief D17 固定读者 Epoch 回收域：手写实现区。
 */
#pragma once
#include <atomic>
#include <cstdint>
#include <limits>
#include <utility>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class EpochDomain {
   public:
    /** @brief 初始化固定槽位
     * @param reader_count 正数量
     */
    explicit EpochDomain(std::size_t reader_count)
        : reader_count_(reader_count), active_(reader_count) {
        if (reader_count == 0) {
            throw std::invalid_argument("reader_count must be positive");
        }
        for (auto& slot : active_) {
            slot.store(kInactive, std::memory_order_seq_cst);
        }
    }
    /** @brief 进入读临界区并校验代次
     * @param reader_id 独占合法槽号
     */
    void enter(std::size_t reader_id) {
        check_reader(reader_id);
        for (;;) {
            const uint64_t epoch = epoch_.load(std::memory_order_acquire);
            active_[reader_id].store(epoch, std::memory_order_relaxed);
            if (epoch_.load(std::memory_order_acquire) == epoch) return;
        }
    }
    /** @brief 退出读临界区
     * @param reader_id 已进入的合法槽号
     */
    void leave(std::size_t reader_id) {
        check_reader(reader_id);
        active_[reader_id].store(kInactive, std::memory_order_release);
    }
    /** @brief 登记旧对象释放函数并推进代次
     * @param reclaim 不可抛异常或重入，所有权交给域
     */
    void retire(std::function<void()> reclaim) {
        const std::uint64_t epoch = epoch_.load(std::memory_order_acquire);
        retired_.emplace_back(std::make_pair(epoch, std::move(reclaim)));
        epoch_.store(epoch + 1, std::memory_order_release);
    }
    /** @brief 扫描并释放安全退休对象
     * @return 本次执行 callback 个数
     */
    std::size_t collect() {
        std::uint64_t min_active = std::numeric_limits<std::uint64_t>::max();
        for (const auto& slot : active_) {
            const std::uint64_t epoch = slot.load(std::memory_order_acquire);
            if (epoch != kInactive && epoch < min_active) {
                min_active = epoch;
            }
        }

        std::size_t collected = 0;
        for (auto it = retired_.begin(); it != retired_.end();) {
            if (it->first < min_active) {
                auto callback = std::move(it->second);
                it = retired_.erase(it);
                callback();
                collected++;
            } else {
                ++it;
            }
        }

        return collected;
    }
    /** @brief 由写者查询退休队列大小
     * @return 尚未释放数量
     */
    std::size_t pending() const {
        return retired_.size();
    }

    ~EpochDomain() {
        for (auto& item : retired_) {
            item.second();
        }
    }

   private:
    static constexpr std::uint64_t kInactive = 0;

    void check_reader(std::size_t reader_id) const {
        if (reader_id >= reader_count_) {
            throw std::out_of_range("reader_id out of range");
        }
    }
    std::size_t reader_count_{0};
    std::atomic<std::uint64_t> epoch_{1};
    std::vector<std::atomic<std::uint64_t>> active_;
    std::deque<std::pair<std::uint64_t, std::function<void()>>> retired_;
};
}  // namespace daily

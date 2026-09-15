/** @file solution.hpp
 * @brief 已完成的 D00 计数器，用于体验测试与评分命令。
 */
#pragma once
#include <atomic>
namespace daily {
/** @brief 通过标准原子操作演示评分流程，不作为 D02 的 CAS 练习答案。 */
class Counter {
   public:
    /** @brief 增加计数。
     * @param delta 非负增量，测试不溢出 int。
     * @return 原值。
     */
    int add(int delta) {
        return value_.fetch_add(delta);
    }
    /** @brief 读取累计值。
     * @return 当前计数。
     */
    int value() const {
        return value_.load();
    }

   private:
    std::atomic<int> value_{0};
};
}  // namespace daily

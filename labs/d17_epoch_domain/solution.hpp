/**
 * @file solution.hpp
 * @brief D17 固定读者 Epoch 回收域：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class EpochDomain {
   public:
    /** @brief 初始化固定槽位
     * @param reader_count 正数量
     */
    explicit EpochDomain(std::size_t reader_count) {
        (void)reader_count;
        lab::todo();
    }
    /** @brief 进入读临界区并校验代次
     * @param reader_id 独占合法槽号
     */
    void enter(std::size_t reader_id) {
        (void)reader_id;
        lab::todo();
    }
    /** @brief 退出读临界区
     * @param reader_id 已进入的合法槽号
     */
    void leave(std::size_t reader_id) {
        (void)reader_id;
        lab::todo();
    }
    /** @brief 登记旧对象释放函数并推进代次
     * @param reclaim 不可抛异常或重入，所有权交给域
     */
    void retire(std::function<void()> reclaim) {
        (void)reclaim;
        lab::todo();
    }
    /** @brief 扫描并释放安全退休对象
     * @return 本次执行 callback 个数
     */
    std::size_t collect() {
        lab::todo();
    }
    /** @brief 由写者查询退休队列大小
     * @return 尚未释放数量
     */
    std::size_t pending() const {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

/**
 * @file solution.hpp
 * @brief D18 COW MRSW Epoch-RCU 哈希表：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class RcuMap {
   public:
    /** @brief 建立固定桶与读者槽
     * @param bucket_count 正的 2 次幂
     * @param reader_count 正读者数
     */
    RcuMap(std::size_t bucket_count, std::size_t reader_count) {
        (void)bucket_count;
        (void)reader_count;
        lab::todo();
    }
    /** @brief 写者复制目标桶并发布
     * @param key 任意 int 键
     * @param value 新值
     */
    void put(int key, int value) {
        (void)key;
        (void)value;
        lab::todo();
    }
    /** @brief 写者删除键并发布新桶
     * @param key 待删键
     * @return 原先存在为 true
     */
    bool erase(int key) {
        (void)key;
        lab::todo();
    }
    /** @brief 在受保护临界区复制结果
     * @param reader_id 独占合法槽号
     * @param key 待查键
     * @return 不存在为 nullopt
     */
    std::optional<int> find(std::size_t reader_id, int key) const {
        (void)reader_id;
        (void)key;
        lab::todo();
    }
    /** @brief 在保护范围内调用 callback，异常时也退出
     * @param reader_id 独占合法槽号
     * @param key 待查键
     * @param callback 禁止引用逃逸或重入，同步调用
     * @return 存在并调用为 true
     */
    bool with_value(std::size_t reader_id, int key,
                    const std::function<void(const int&)>& callback) const {
        (void)reader_id;
        (void)key;
        (void)callback;
        lab::todo();
    }
    /** @brief 写者释放安全退休快照
     * @return 释放数量
     */
    std::size_t collect() {
        lab::todo();
    }
    /** @brief 写者观察退休积压
     * @return 未释放快照数
     */
    std::size_t pending() const {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

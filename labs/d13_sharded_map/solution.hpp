/**
 * @file solution.hpp
 * @brief D13 分片 Mutex 哈希表基线：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class IntMap {
   public:
    /** @brief 初始化固定数量分片
     * @param shards 正整数
     */
    explicit IntMap(std::size_t shards) {
        (void)shards;
        lab::todo();
    }
    /** @brief 插入或覆盖键值
     * @param key 任意 int 键
     * @param value 待保存值
     */
    void put(int key, int value) {
        (void)key;
        (void)value;
        lab::todo();
    }
    /** @brief 删除一个键
     * @param key 待删键
     * @return 原先存在为 true
     */
    bool erase(int key) {
        (void)key;
        lab::todo();
    }
    /** @brief 查找并复制结果
     * @param key 查询键
     * @return 不存在为 nullopt
     */
    std::optional<int> find(int key) const {
        (void)key;
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

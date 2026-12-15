/**
 * @file solution.hpp
 * @brief D13 分片 Mutex 哈希表基线：手写实现区。
 */
#pragma once
#include <cstddef>
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class IntMap {
   public:
    /** @brief 初始化固定数量分片
     * @param shards 正整数
     */
    explicit IntMap(std::size_t shards) : shards_(shards) {
        if (shards == 0) {
            throw std::invalid_argument("shards must be positive");
        }
        maps_ = std::make_unique<NodeMap[]>(shards);
    }
    /** @brief 插入或覆盖键值
     * @param key 任意 int 键
     * @param value 待保存值
     */
    void put(int key, int value) {
        int hashed_key = hash_(key) % shards_;
        std::lock_guard<std::mutex> lk(maps_[hashed_key].mtx_);
        maps_[hashed_key].map_[key] = value;
        return;
    }
    /** @brief 删除一个键
     * @param key 待删键
     * @return 原先存在为 true
     */
    bool erase(int key) {
        int hashed_key = hash_(key) % shards_;
        std::lock_guard<std::mutex> lk(maps_[hashed_key].mtx_);
        return maps_[hashed_key].map_.erase(key);
    }
    /** @brief 查找并复制结果
     * @param key 查询键
     * @return 不存在为 nullopt
     */
    std::optional<int> find(int key) const {
        int hashed_key = hash_(key) % shards_;
        std::lock_guard<std::mutex> lk(maps_[hashed_key].mtx_);
        if (auto it = maps_[hashed_key].map_.find(key); it != maps_[hashed_key].map_.end()) {
            return it->second;
        }
        return std::nullopt;
    }

   private:
    struct NodeMap {
        std::mutex mtx_;
        std::unordered_map<int, int> map_;
    };
    std::unique_ptr<NodeMap[]> maps_;
    std::size_t shards_;
    std::hash<int> hash_;
};
}  // namespace daily

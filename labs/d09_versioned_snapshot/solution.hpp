/**
 * @file solution.hpp
 * @brief D09 C++ 合法的版本快照：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class VersionedSnapshot {
   public:
    /** @brief 由单写者发布逻辑一致数据对
     * @param value 有限范围整数
     */
    void store(int value) {
        (void)value;
        lab::todo();
    }
    /** @brief 读取同一版本的两个字段
     * @return {value, -value}
     */
    std::pair<int, int> load() const {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

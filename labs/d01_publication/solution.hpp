/**
 * @file solution.hpp
 * @brief D01 一次性发布与读取：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
struct Payload {
    int value{};     ///< 业务数据。
    int checksum{};  ///< 测试使用 value 的相反数校验完整性。
};
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Mailbox {
   public:
    /** @brief 由唯一写者发布一次完整载荷
     * @param value 待发布副本
     */
    void publish(Payload value) {
        (void)value;
        lab::todo();
    }
    /** @brief 尝试读取已发布载荷
     * @return 未发布为 nullopt，否则为副本
     */
    std::optional<Payload> try_read() const {
        lab::todo();
    }

   private:
    // TODO: 添加状态，说明每个共享字段的所有权。
};
}  // namespace daily

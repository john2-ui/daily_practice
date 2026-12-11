/**
 * @file solution.hpp
 * @brief D01 一次性发布与读取：手写实现区。
 */
#pragma once
#include <atomic>
#include <optional>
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
        if (published_.load(std::memory_order_acquire)) {
            return;
        }
        payload_ = value;
        published_.store(true, std::memory_order_release);
    }
    /** @brief 尝试读取已发布载荷
     * @return 未发布为 nullopt，否则为副本
     */
    std::optional<Payload> try_read() const {
        if (published_.load(std::memory_order_acquire)) {
            return std::make_optional(payload_);
        }
        return std::nullopt;
    }

   private:
    Payload payload_{};
    std::atomic<bool> published_{false};
};
}  // namespace daily

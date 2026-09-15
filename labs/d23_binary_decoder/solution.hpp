/**
 * @file solution.hpp
 * @brief D23 无越界二进制行情 Decoder：手写实现区。
 */
#pragma once
#include "lab_headers.hpp"

namespace daily {
struct Message {
    std::uint32_t sequence{};     ///< 无符号报文序号。
    std::uint32_t price_ticks{};  ///< 整数价格档位，不是浮点金额。
};
/** @brief 解析并校验完整报文
 * @param data 只读字节区，空指针返回 nullopt
 * @param size 可读字节数
 * @return 无效报文为 nullopt
 */
inline std::optional<Message> decode(const std::uint8_t* data, std::size_t size) {
    (void)data;
    (void)size;
    lab::todo();
}
}  // namespace daily

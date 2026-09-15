/** @file decoder.hpp
 * @brief decoder 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    std::array<std::uint8_t, 12> bytes{{0xA1, 1, 0, 12, 0, 0, 0, 7, 0, 0, 1, 2}};
    auto m = decode(bytes.data(), bytes.size());
    CHECK(m && m->sequence == 7 && m->price_ticks == 258);
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    std::array<std::uint8_t, 13> bytes{{0xA1, 1, 0, 12, 0, 0, 0, 7, 0, 0, 1, 2, 0}};
    CHECK(!decode(nullptr, 12));
    for (std::size_t n = 0; n < 12; ++n) CHECK(!decode(bytes.data(), n));
    CHECK(!decode(bytes.data(), 13));
    for (std::size_t index = 0; index < 4; ++index) {
        auto saved = bytes[index];
        bytes[index] ^= 0xFF;
        CHECK(!decode(bytes.data(), 12));
        bytes[index] = saved;
    }
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        auto sequence = static_cast<std::uint32_t>(rng()),
             price = static_cast<std::uint32_t>(rng());
        std::array<std::uint8_t, 13> bytes{};
        auto p = bytes.data() + 1;
        p[0] = 0xA1;
        p[1] = 1;
        p[2] = 0;
        p[3] = 12;
        for (int j = 0; j < 4; ++j) {
            p[4 + j] = static_cast<std::uint8_t>(sequence >> (24 - 8 * j));
            p[8 + j] = static_cast<std::uint8_t>(price >> (24 - 8 * j));
        }
        auto m = decode(p, 12);
        CHECK(m && m->sequence == sequence && m->price_ticks == price);
    }
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        std::size_t n = rng() % 32;
        std::vector<std::uint8_t> bytes(n);
        for (auto& b : bytes) b = static_cast<std::uint8_t>(rng());
        auto m = decode(bytes.data(), n);
        bool valid =
            n == 12 && bytes[0] == 0xA1 && bytes[1] == 1 && bytes[2] == 0 && bytes[3] == 12;
        CHECK(static_cast<bool>(m) == valid);
    }
}

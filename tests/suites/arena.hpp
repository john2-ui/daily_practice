/** @file arena.hpp
 * @brief arena 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    Arena a(128);
    auto p = a.allocate(8, 8);
    auto q = a.allocate(8, 8);
    CHECK(p && q && p != q);
    CHECK(reinterpret_cast<std::uintptr_t>(p) % 8 == 0);
    std::memset(p, 17, 8);
    std::memset(q, 23, 8);
    CHECK(p[0] == std::byte{17});
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    Arena empty(0);
    CHECK(!empty.allocate(1, 1));
    Arena a(128);
    THROWS(a.allocate(0, 1), std::invalid_argument);
    THROWS(a.allocate(1, 0), std::invalid_argument);
    THROWS(a.allocate(1, 3), std::invalid_argument);
    THROWS(a.allocate(1, 128), std::invalid_argument);
    CHECK(!a.allocate(std::numeric_limits<std::size_t>::max(), 64));
    CHECK(a.allocate(128, 1));
    CHECK(!a.allocate(1, 1));
    a.reset();
    CHECK(a.allocate(128, 1));
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    Arena a(4096);
    std::mt19937_64 rng(lab::seed);
    std::vector<std::pair<std::byte*, std::size_t>> blocks;
    for (std::size_t i = 0; i < std::min<std::size_t>(lab::iterations, 1000); ++i) {
        auto bytes = 1 + rng() % 32, alignment = std::uint64_t{1} << (rng() % 7);
        auto p = a.allocate(bytes, alignment);
        if (!p) break;
        CHECK(reinterpret_cast<std::uintptr_t>(p) % alignment == 0);
        for (auto b : blocks) {
            auto left = reinterpret_cast<std::uintptr_t>(p),
                 right = reinterpret_cast<std::uintptr_t>(b.first);
            CHECK(left + bytes <= right || right + b.second <= left);
        }
        blocks.push_back({p, bytes});
        std::memset(p, static_cast<int>(blocks.size() % 255), bytes);
    }
    for (std::size_t i = 0; i < blocks.size(); ++i)
        for (std::size_t j = 0; j < blocks[i].second; ++j)
            CHECK(blocks[i].first[j] == std::byte{static_cast<unsigned char>((i + 1) % 255)});
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    Arena a(1024);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        for (int j = 0; j < 16; ++j) {
            auto p = a.allocate(64, 1);
            CHECK(p);
            std::memset(p, j, 64);
        }
        CHECK(!a.allocate(1, 1));
        a.reset();
    }
}

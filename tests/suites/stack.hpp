/** @file stack.hpp
 * @brief stack 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    Stack s;
    Node a{1, nullptr}, b{2, nullptr};
    CHECK(!s.pop());
    s.push(&a);
    s.push(&b);
    CHECK(s.pop() == &b);
    CHECK(s.pop() == &a);
    CHECK(!s.pop());
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    Stack s;
    Node node{std::numeric_limits<int>::min(), nullptr};
    s.push(&node);
    auto p = s.pop();
    CHECK(p == &node && p->value == std::numeric_limits<int>::min());
    CHECK(!s.pop());
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    Stack s;
    std::vector<Node> nodes(lab::iterations);
    std::vector<Node*> expected;
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        nodes[i].value = static_cast<int>(i);
        s.push(&nodes[i]);
        expected.push_back(&nodes[i]);
        if (rng() % 2) {
            CHECK(s.pop() == expected.back());
            expected.pop_back();
        }
    }
    while (!expected.empty()) {
        CHECK(s.pop() == expected.back());
        expected.pop_back();
    }
    CHECK(!s.pop());
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    Stack s;
    const auto total = 4 * lab::iterations;
    std::vector<Node> nodes(total);
    std::vector<std::atomic<int>> seen(total);
    for (std::size_t i = 0; i < total; ++i) {
        nodes[i].value = static_cast<int>(i);
        seen[i] = 0;
    }
    std::atomic<std::size_t> received{0};
    lab::parallel(8, [&](std::size_t id) {
        if (id < 4) {
            for (std::size_t i = 0; i < lab::iterations; ++i) {
                s.push(&nodes[id * lab::iterations + i]);
                lab::perturb(i);
            }
        } else {
            while (received < total) {
                auto node = s.pop();
                if (node) {
                    CHECK(node->value >= 0 && static_cast<std::size_t>(node->value) < total);
                    CHECK(seen[node->value].fetch_add(1) == 0);
                    ++received;
                } else
                    std::this_thread::yield();
            }
        }
    });
    CHECK(!s.pop());
    for (auto& x : seen) CHECK(x == 1);
}

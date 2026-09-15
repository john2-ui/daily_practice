/** @file queue.hpp
 * @brief queue 的公开行为测试；不依赖练习私有实现。
 */
#pragma once
#include "check.hpp"
using namespace daily;

/** @brief 正常行为验证。 */
inline void basic() {
    IntQueue q(2);
    CHECK(!q.try_pop());
    CHECK(q.try_push(3));
    CHECK(q.try_push(5));
    CHECK(!q.try_push(9));
    CHECK(q.try_pop() == 3);
    CHECK(q.try_pop() == 5);
    CHECK(!q.try_pop());
}
/** @brief 边界与生命周期验证。 */
inline void edge() {
    THROWS(IntQueue(0), std::invalid_argument);
#if LAB_ID == 12
    THROWS(IntQueue(1), std::invalid_argument);
    THROWS(IntQueue(3), std::invalid_argument);
    const std::size_t capacity = 2;
#else
    const std::size_t capacity = 1;
#endif
    IntQueue q(capacity);
    for (int i = 0; i < 1000; ++i) {
        for (std::size_t j = 0; j < capacity; ++j) CHECK(q.try_push(i));
        CHECK(!q.try_push(-1));
        for (std::size_t j = 0; j < capacity; ++j) CHECK(q.try_pop() == i);
        CHECK(!q.try_pop());
    }
}
/** @brief 固定种子参考模型或状态序列验证。 */
inline void model() {
    IntQueue q(8);
    std::deque<int> reference;
    std::mt19937_64 rng(lab::seed);
    for (std::size_t i = 0; i < lab::iterations; ++i) {
        if (rng() % 2) {
            int v = static_cast<int>(rng() % 1000);
            bool can = reference.size() < 8;
            CHECK(q.try_push(v) == can);
            if (can) reference.push_back(v);
        } else {
            auto v = q.try_pop();
            if (reference.empty())
                CHECK(!v);
            else {
                CHECK(v == reference.front());
                reference.pop_front();
            }
        }
    }
    while (!reference.empty()) {
        CHECK(q.try_pop() == reference.front());
        reference.pop_front();
    }
    CHECK(!q.try_pop());
}
/** @brief 并发交错或大样本压力验证。 */
inline void stress() {
    // 先独立验证一个生产者到一个消费者的顺序。
    {
        IntQueue q(2);
        lab::parallel(2, [&](std::size_t id) {
            for (std::size_t i = 0; i < lab::iterations; ++i) {
                if (id == 0) {
                    while (!q.try_push(static_cast<int>(i))) std::this_thread::yield();
                } else {
                    std::optional<int> value;
                    while (!(value = q.try_pop())) std::this_thread::yield();
                    CHECK(*value == static_cast<int>(i));
                }
                lab::perturb(i);
            }
        });
        CHECK(!q.try_pop());
    }
#if LAB_ID == 12
    IntQueue q(4);
    const auto total = 4 * lab::iterations;
    std::vector<std::atomic<int>> seen(total);
    for (auto& s : seen) s.store(0);
    std::atomic<std::size_t> received{0};
    lab::parallel(8, [&](std::size_t id) {
        if (id < 4) {
            for (std::size_t i = 0; i < lab::iterations; ++i) {
                int value = static_cast<int>(id * lab::iterations + i);
                while (!q.try_push(value)) std::this_thread::yield();
                lab::perturb(i);
            }
        } else {
            while (received.load() < total) {
                auto value = q.try_pop();
                if (value) {
                    CHECK(*value >= 0 && static_cast<std::size_t>(*value) < total);
                    CHECK(seen[*value].fetch_add(1) == 0);
                    ++received;
                } else
                    std::this_thread::yield();
            }
        }
    });
    for (auto& value : seen) CHECK(value == 1);
    CHECK(!q.try_pop());

    // 单消费者观察多个生产者各自的次序，避免多消费者返回调度混淆消费顺序。
    IntQueue ordered(4);
    std::array<int, 4> previous{{-1, -1, -1, -1}};
    lab::parallel(5, [&](std::size_t id) {
        if (id < 4) {
            for (std::size_t i = 0; i < lab::iterations; ++i) {
                while (!ordered.try_push(static_cast<int>(id * lab::iterations + i)))
                    std::this_thread::yield();
                lab::perturb(i);
            }
        } else {
            for (std::size_t i = 0; i < total; ++i) {
                std::optional<int> value;
                while (!(value = ordered.try_pop())) std::this_thread::yield();
                CHECK(*value >= 0 && static_cast<std::size_t>(*value) < total);
                auto producer = static_cast<std::size_t>(*value) / lab::iterations;
                auto index = static_cast<int>(static_cast<std::size_t>(*value) % lab::iterations);
                CHECK(index == previous[producer] + 1);
                previous[producer] = index;
            }
        }
    });
#endif
}

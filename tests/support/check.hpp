/** @file check.hpp
 * @brief 常开断言、固定种子与可传播线程异常的测试辅助。
 */
#pragma once
#include <iostream>
#include <random>

#include "lab_headers.hpp"

namespace lab {
inline std::uint64_t seed = 20260915;
inline std::size_t iterations = 2000;

/** @brief 断言失败时抛异常；不会因 NDEBUG 失效。
 * @param ok 断言条件。
 * @param expression 失败的表达式与位置。
 */
inline void require(bool ok, const std::string& expression) {
    if (!ok) throw std::runtime_error(expression);
}

/** @brief 并发执行并在全部 join 后传播首个异常。
 * @param count 线程数量。
 * @param task 接收线程序号的任务，必须自行满足被测组件的并发契约。
 */
template <class F>
void parallel(std::size_t count, F task) {
    std::vector<std::thread> threads;
    std::vector<std::exception_ptr> errors(count);
    try {
        for (std::size_t i = 0; i < count; ++i) {
            threads.emplace_back([&, i] {
                try {
                    task(i);
                } catch (...) {
                    errors[i] = std::current_exception();
                }
            });
        }
    } catch (...) {
        for (auto& thread : threads) thread.join();
        throw;
    }
    for (auto& thread : threads) thread.join();
    for (const auto& error : errors)
        if (error) std::rethrow_exception(error);
}

/** @brief 在并发循环中加入由种子决定的调度扰动。
 * @param step 当前循环位置，不访问共享随机引擎。
 */
inline void perturb(std::size_t step) {
    if ((step + seed) % 17 == 0) std::this_thread::yield();
}
}  // namespace lab
#define CHECK(...)                                 \
    lab::require(static_cast<bool>((__VA_ARGS__)), \
                 std::string(__FILE__) + ":" + std::to_string(__LINE__) + " " #__VA_ARGS__)
#define THROWS(expr, type)      \
    do {                        \
        bool caught = false;    \
        try {                   \
            (void)(expr);       \
        } catch (const type&) { \
            caught = true;      \
        }                       \
        CHECK(caught);          \
    } while (false)

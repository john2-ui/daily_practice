/** @file benchmark.cpp
 * @brief 匹配工作负载基准：线程先创建，断言放在计时区外，无绝对性能门槛。
 */
#ifdef LAB_ORACLE
#include "oracles.hpp"
#else
#include "solution.hpp"
#endif
#include "check.hpp"

/** @brief 对固定 worker 数执行一次同步启动的批次。
 * @param count 线程数。
 * @param task 每个线程的批量操作，参数为线程编号。
 * @return 纳秒总耗时，包含启动同步、完成协调与 join。
 */
template <class F>
std::int64_t batch(std::size_t count, F task) {
    std::atomic<std::size_t> ready{0};
    std::atomic<bool> start{false};
    std::vector<std::exception_ptr> errors(count);
    std::vector<std::thread> threads;
    try {
        for (std::size_t id = 0; id < count; ++id)
            threads.emplace_back([&, id] {
                ++ready;
                while (!start.load()) std::this_thread::yield();
                try {
                    task(id);
                } catch (...) {
                    errors[id] = std::current_exception();
                }
            });
    } catch (...) {
        start = true;
        for (auto& thread : threads) thread.join();
        throw;
    }
    while (ready.load() != count) std::this_thread::yield();
    auto begin = std::chrono::steady_clock::now();
    start = true;
    for (auto& thread : threads) thread.join();
    auto end = std::chrono::steady_clock::now();
    for (auto error : errors)
        if (error) std::rethrow_exception(error);
    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin).count();
}

/** @brief 运行当前 Lab 的匹配批次，校验结果后输出 JSON。
 * @param argc 必须为 2。
 * @param argv 程序名和每线程迭代次数。
 * @return 0 为完整且有效的测量，非零为参数或正确性错误。
 */
int main(int argc, char** argv) {
    if (argc != 2) return 2;
    try {
        const auto n = std::stoull(argv[1]);
        if (n == 0 || n > 1000000) return 2;
        std::int64_t elapsed = 0;
        std::uint64_t operations = 0;
        std::uint64_t checksum = 0;
#if LAB_ID == 3
        daily::StripedCounter counter;
        elapsed = batch(4, [&](std::size_t id) {
            for (std::size_t i = 0; i < n; ++i) counter.add(id, 1);
        });
        checksum = counter.sum();
        CHECK(checksum == 4 * n);
        operations = 4 * n;
#elif LAB_ID >= 4 && LAB_ID <= 6
        daily::Lock lock;
        std::uint64_t counter = 0;
        elapsed = batch(4, [&](std::size_t) {
            for (std::size_t i = 0; i < n; ++i) {
                std::lock_guard<daily::Lock> guard(lock);
                ++counter;
            }
        });
        checksum = counter;
        CHECK(checksum == 4 * n);
        operations = 4 * n;
#elif LAB_ID == 10
        daily::IntQueue queue(1024);
        std::vector<int> received(n);
        elapsed = batch(2, [&](std::size_t id) {
            for (std::size_t i = 0; i < n; ++i) {
                if (id == 0) {
                    while (!queue.try_push(static_cast<int>(i))) std::this_thread::yield();
                } else {
                    std::optional<int> value;
                    while (!(value = queue.try_pop())) std::this_thread::yield();
                    received[i] = *value;
                }
            }
        });
        for (std::size_t i = 0; i < n; ++i) {
            CHECK(received[i] == static_cast<int>(i));
            checksum += received[i];
        }
        operations = 2 * n;
#elif LAB_ID == 12
        daily::IntQueue queue(1024);
        std::vector<std::vector<int> > received(4, std::vector<int>(n));
        elapsed = batch(8, [&](std::size_t id) {
            for (std::size_t i = 0; i < n; ++i) {
                if (id < 4) {
                    while (!queue.try_push(static_cast<int>(id * n + i))) std::this_thread::yield();
                } else {
                    std::optional<int> value;
                    while (!(value = queue.try_pop())) std::this_thread::yield();
                    received[id - 4][i] = *value;
                }
            }
        });
        std::vector<int> all;
        for (auto& values : received) all.insert(all.end(), values.begin(), values.end());
        std::sort(all.begin(), all.end());
        for (std::size_t i = 0; i < all.size(); ++i) {
            CHECK(all[i] == static_cast<int>(i));
            checksum += all[i];
        }
        operations = 8 * n;
#elif LAB_ID == 13 || LAB_ID == 18
#if LAB_ID == 13
        daily::IntMap map(16);
#else
        daily::RcuMap map(16, 4);
#endif
        for (int key = 0; key < 256; ++key) map.put(key, key);
        std::array<std::uint64_t, 4> sums{};
        elapsed = batch(4, [&](std::size_t id) {
            for (std::size_t i = 0; i < n; ++i) {
                int key = static_cast<int>((i * 17 + id) % 256);
#if LAB_ID == 13
                auto value = map.find(key);
#else
        auto value=map.find(id,key);
#endif
                if (!value) throw std::runtime_error("benchmark missing key");
                sums[id] += static_cast<std::uint64_t>(*value);
            }
        });
        std::uint64_t expected = 0;
        for (std::size_t id = 0; id < 4; ++id)
            for (std::size_t i = 0; i < n; ++i) expected += (i * 17 + id) % 256;
        for (auto sum : sums) checksum += sum;
        CHECK(checksum == expected);
        operations = 4 * n;
#else
#error No workload for this Lab
#endif
        std::cout << "{\"elapsed_ns\":" << elapsed << ",\"operations\":" << operations
                  << ",\"checksum\":" << checksum << "}\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

/** @file lab_headers.hpp
 * @brief 练习常用标准库头文件与待实现异常；无第三方依赖。
 */
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <deque>
#include <exception>
#include <functional>
#include <future>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <new>
#include <optional>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

namespace lab {
/** @brief 明确报告手写区尚未完成，避免空实现被误判通过。 */
[[noreturn]] inline void todo() {
    throw std::logic_error("TODO: implement solution.hpp");
}
}  // namespace lab

/** @file oracles.hpp
 * @brief 仅供测试维护者使用的标准库行为基线，不是无锁题参考答案。
 * @details 锁、map、shared_ptr 用来独立验证 API 与测试断言；故意不满足部分 Lab 的算法约束。
 * ponytail: 基线允许全局锁与线性扫描，不用作性能目标或学员解答。
 */
#pragma once
#include "lab_headers.hpp"

#if LAB_ID == 1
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
        std::lock_guard<std::mutex> guard(mutex_);
        value_ = value;
    }
    /** @brief 尝试读取已发布载荷
     * @return 未发布为 nullopt，否则为副本
     */
    std::optional<Payload> try_read() const {
        std::lock_guard<std::mutex> guard(mutex_);
        return value_;
    }

   private:
    mutable std::mutex mutex_;
    std::optional<Payload> value_;
};
}  // namespace daily

#elif LAB_ID == 2
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Counter {
   public:
    /** @brief 原子增加并返回旧值
     * @param delta 非负增量
     * @return 更新前的值
     */
    std::int64_t add(std::int64_t delta) {
        std::lock_guard<std::mutex> guard(mutex_);
        auto old = value_;
        value_ += delta;
        return old;
    }
    /** @brief 读取当前计数
     * @return 当前值
     */
    std::int64_t value() const {
        std::lock_guard<std::mutex> guard(mutex_);
        return value_;
    }

   private:
    mutable std::mutex mutex_;
    std::int64_t value_ = 0;
};
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class AtomicMax {
   public:
    /** @brief 原子更新最大值
     * @param value 候选值
     */
    void update(std::int64_t value) {
        std::lock_guard<std::mutex> guard(mutex_);
        value_ = std::max(value_, value);
    }
    /** @brief 读取已观察的最大值
     * @return 初始值为 INT64_MIN
     */
    std::int64_t value() const {
        std::lock_guard<std::mutex> guard(mutex_);
        return value_;
    }

   private:
    mutable std::mutex mutex_;
    std::int64_t value_ = std::numeric_limits<std::int64_t>::min();
};
}  // namespace daily

#elif LAB_ID == 3
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class StripedCounter {
   public:
    /** @brief 增加调用线程拥有的槽
     * @param slot_id 0..3，超界抛 out_of_range
     * @param delta 非负增量
     */
    void add(std::size_t slot_id, std::uint64_t delta) {
        std::lock_guard<std::mutex> guard(mutex_);
        slots_.at(slot_id) += delta;
    }
    /** @brief 逐槽统计，不承诺一致瞬间快照
     * @return 所有槽当前读数之和
     */
    std::uint64_t sum() const {
        std::lock_guard<std::mutex> guard(mutex_);
        std::uint64_t total = 0;
        for (auto value : slots_) total += value;
        return total;
    }

   private:
    mutable std::mutex mutex_;
    std::array<std::uint64_t, 4> slots_{};
};
}  // namespace daily

#elif LAB_ID == 4
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Lock {
   public:
    /** @brief 获取独占所有权
     */
    void lock() {
        mutex_.lock();
    }
    /** @brief 由当前持有者释放独占所有权
     */
    void unlock() {
        mutex_.unlock();
    }

   private:
    std::mutex mutex_;
};
}  // namespace daily

#elif LAB_ID == 5
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Lock {
   public:
    /** @brief 获取独占所有权
     */
    void lock() {
        mutex_.lock();
    }
    /** @brief 由当前持有者释放独占所有权
     */
    void unlock() {
        mutex_.unlock();
    }

   private:
    std::mutex mutex_;
};
}  // namespace daily

#elif LAB_ID == 6
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Lock {
   public:
    /** @brief 获取独占所有权
     */
    void lock() {
        mutex_.lock();
    }
    /** @brief 由当前持有者释放独占所有权
     */
    void unlock() {
        mutex_.unlock();
    }

   private:
    std::mutex mutex_;
};
}  // namespace daily

#elif LAB_ID == 7
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Semaphore {
   public:
    /** @brief 初始化许可数
     * @param permits 非负，负数抛 invalid_argument
     */
    explicit Semaphore(int permits) {
        if (permits < 0) throw std::invalid_argument("permits");
        permits_ = permits;
    }
    /** @brief 等待并消费一个许可
     */
    void acquire() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [&] { return permits_ > 0; });
        --permits_;
    }
    /** @brief 立即尝试消费许可
     * @return 成功消费为 true
     */
    bool try_acquire() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!permits_) return false;
        --permits_;
        return true;
    }
    /** @brief 增加一个许可并通知等待者
     */
    void release() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            ++permits_;
        }
        cv_.notify_one();
    }

   private:
    std::mutex mutex_;
    std::condition_variable cv_;
    int permits_ = 0;
};
}  // namespace daily

#elif LAB_ID == 8
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Barrier {
   public:
    /** @brief 固定每轮参与数
     * @param parties 大于零，否则 invalid_argument
     */
    explicit Barrier(std::size_t parties) {
        if (!parties) throw std::invalid_argument("parties");
        parties_ = parties;
    }
    /** @brief 到达当前轮并等待所有参与者
     */
    void arrive_and_wait() {
        std::unique_lock<std::mutex> lock(mutex_);
        auto generation = generation_;
        if (++arrived_ == parties_) {
            arrived_ = 0;
            ++generation_;
            cv_.notify_all();
        } else
            cv_.wait(lock, [&] { return generation_ != generation; });
    }

   private:
    std::mutex mutex_;
    std::condition_variable cv_;
    std::size_t parties_ = 0, arrived_ = 0, generation_ = 0;
};
}  // namespace daily

#elif LAB_ID == 9
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class VersionedSnapshot {
   public:
    /** @brief 由单写者发布逻辑一致数据对
     * @param value 有限范围整数
     */
    void store(int value) {
        std::lock_guard<std::mutex> guard(mutex_);
        value_ = {value, -value};
    }
    /** @brief 读取同一版本的两个字段
     * @return {value, -value}
     */
    std::pair<int, int> load() const {
        std::lock_guard<std::mutex> guard(mutex_);
        return value_;
    }

   private:
    mutable std::mutex mutex_;
    std::pair<int, int> value_{0, 0};
};
}  // namespace daily

#elif LAB_ID == 10
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class IntQueue {
   public:
    /** @brief 初始化有界队列
     * @param capacity 容量，合法性见契约
     */
    explicit IntQueue(std::size_t capacity) {
        if (!capacity) throw std::invalid_argument("capacity");
        capacity_ = capacity;
    }
    /** @brief 立即尝试放入元素
     * @param value 待入队值
     * @return 成功为 true，失败不入队
     */
    bool try_push(int value) {
        std::lock_guard<std::mutex> guard(mutex_);
        if (queue_.size() == capacity_) return false;
        queue_.push_back(value);
        return true;
    }
    /** @brief 立即尝试取出元素
     * @return 成功为值，未能取得为 nullopt
     */
    std::optional<int> try_pop() {
        std::lock_guard<std::mutex> guard(mutex_);
        if (queue_.empty()) return std::nullopt;
        int value = queue_.front();
        queue_.pop_front();
        return value;
    }

   private:
    std::mutex mutex_;
    std::deque<int> queue_;
    std::size_t capacity_ = 0;
};
}  // namespace daily

#elif LAB_ID == 11
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Channel {
   public:
    /** @brief 初始化通道
     * @param capacity 正容量
     */
    explicit Channel(std::size_t capacity) {
        if (!capacity) throw std::invalid_argument("capacity");
        capacity_ = capacity;
    }
    /** @brief 等待空间或关闭
     * @param value 待发送值
     * @return 入队 true，关闭 false
     */
    bool send(int value) {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [&] { return closed_ || queue_.size() < capacity_; });
        if (closed_) return false;
        queue_.push_back(value);
        cv_.notify_all();
        return true;
    }
    /** @brief 等待数据或关闭
     * @return 收到值，关闭且空为 nullopt
     */
    std::optional<int> receive() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [&] { return closed_ || !queue_.empty(); });
        if (queue_.empty()) return std::nullopt;
        int value = queue_.front();
        queue_.pop_front();
        cv_.notify_all();
        return value;
    }
    /** @brief 幂等关闭并唤醒等待线程
     */
    void close() {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            closed_ = true;
        }
        cv_.notify_all();
    }

   private:
    std::mutex mutex_;
    std::condition_variable cv_;
    std::deque<int> queue_;
    std::size_t capacity_ = 0;
    bool closed_ = false;
};
}  // namespace daily

#elif LAB_ID == 12
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class IntQueue {
   public:
    /** @brief 初始化有界队列
     * @param capacity 容量，合法性见契约
     */
    explicit IntQueue(std::size_t capacity) {
        if (capacity < 2 || (capacity & (capacity - 1))) throw std::invalid_argument("capacity");
        capacity_ = capacity;
    }
    /** @brief 立即尝试放入元素
     * @param value 待入队值
     * @return 成功为 true，失败不入队
     */
    bool try_push(int value) {
        std::lock_guard<std::mutex> guard(mutex_);
        if (queue_.size() == capacity_) return false;
        queue_.push_back(value);
        return true;
    }
    /** @brief 立即尝试取出元素
     * @return 成功为值，未能取得为 nullopt
     */
    std::optional<int> try_pop() {
        std::lock_guard<std::mutex> guard(mutex_);
        if (queue_.empty()) return std::nullopt;
        int value = queue_.front();
        queue_.pop_front();
        return value;
    }

   private:
    std::mutex mutex_;
    std::deque<int> queue_;
    std::size_t capacity_ = 0;
};
}  // namespace daily

#elif LAB_ID == 13
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class IntMap {
   public:
    /** @brief 初始化固定数量分片
     * @param shards 正整数
     */
    explicit IntMap(std::size_t shards) {
        if (!shards) throw std::invalid_argument("shards");
    }
    /** @brief 插入或覆盖键值
     * @param key 任意 int 键
     * @param value 待保存值
     */
    void put(int key, int value) {
        std::lock_guard<std::mutex> guard(mutex_);
        values_[key] = value;
    }
    /** @brief 删除一个键
     * @param key 待删键
     * @return 原先存在为 true
     */
    bool erase(int key) {
        std::lock_guard<std::mutex> guard(mutex_);
        return values_.erase(key) != 0;
    }
    /** @brief 查找并复制结果
     * @param key 查询键
     * @return 不存在为 nullopt
     */
    std::optional<int> find(int key) const {
        std::lock_guard<std::mutex> guard(mutex_);
        auto it = values_.find(key);
        if (it == values_.end()) return std::nullopt;
        return it->second;
    }

   private:
    mutable std::mutex mutex_;
    std::map<int, int> values_;
};
}  // namespace daily

#elif LAB_ID == 14
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Arena {
   public:
    /** @brief 申请固定字节容量
     * @param capacity 可为零
     */
    explicit Arena(std::size_t capacity) {
        capacity_ = capacity;
        storage_.resize(capacity + 64);
        auto address = reinterpret_cast<std::uintptr_t>(storage_.data());
        base_ = storage_.data() + ((64 - address % 64) % 64);
    }
    /** @brief 申请对齐区域
     * @param bytes 正字节数
     * @param alignment 1..64 的 2 次幂
     * @return 失败为 nullptr
     */
    std::byte* allocate(std::size_t bytes, std::size_t alignment) {
        if (!bytes || !alignment || alignment > 64 || (alignment & (alignment - 1)))
            throw std::invalid_argument("allocation");
        auto padding = (alignment - offset_ % alignment) % alignment;
        if (padding > capacity_ - offset_ || bytes > capacity_ - offset_ - padding) return nullptr;
        auto ptr = base_ + offset_ + padding;
        offset_ += padding + bytes;
        return ptr;
    }
    /** @brief 全部区域失效，重置游标
     */
    void reset() {
        offset_ = 0;
    }

   private:
    std::vector<std::byte> storage_;
    std::byte* base_ = nullptr;
    std::size_t capacity_ = 0, offset_ = 0;
};
}  // namespace daily

#elif LAB_ID == 15
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class IntPool {
   public:
    /** @brief 预分配固定容量
     * @param capacity 槽数
     */
    explicit IntPool(std::size_t capacity) {
        values_.resize(capacity);
        for (std::size_t i = 0; i < capacity; ++i) free_.push_back(i);
    }
    /** @brief 构造或初始化一个槽
     * @param value 初始值
     * @return 满时 nullptr
     */
    int* create(int value) {
        if (free_.empty()) return nullptr;
        auto i = free_.back();
        free_.pop_back();
        values_[i] = value;
        return &values_[i];
    }
    /** @brief 归还有效槽，nullptr 不做事
     * @param value 本池尚未释放的指针或 nullptr
     */
    void destroy(int* value) {
        if (value) free_.push_back(static_cast<std::size_t>(value - values_.data()));
    }

   private:
    std::vector<int> values_;
    std::vector<std::size_t> free_;
};
}  // namespace daily

#elif LAB_ID == 16
namespace daily {
struct Node {
    int value{};   ///< 发布后只读的值。
    Node* next{};  ///< push 成功后直到全部线程结束前保持不变。
};
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class Stack {
   public:
    /** @brief 把独占未发布节点推入栈
     * @param node 非空，生命周期覆盖全部线程
     */
    void push(Node* node) {
        std::lock_guard<std::mutex> guard(mutex_);
        node->next = head_;
        head_ = node;
    }
    /** @brief 尝试取出栈顶
     * @return 空时 nullptr；调用者暂时不得复用节点
     */
    Node* pop() {
        std::lock_guard<std::mutex> guard(mutex_);
        auto node = head_;
        if (node) head_ = node->next;
        return node;
    }

   private:
    std::mutex mutex_;
    Node* head_ = nullptr;
};
}  // namespace daily

#elif LAB_ID == 17
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class EpochDomain {
   public:
    /** @brief 初始化固定槽位
     * @param reader_count 正数量
     */
    explicit EpochDomain(std::size_t reader_count) {
        if (!reader_count) throw std::invalid_argument("readers");
        active_.resize(reader_count);
    }
    /** @brief 进入读临界区并校验代次
     * @param reader_id 独占合法槽号
     */
    void enter(std::size_t reader_id) {
        std::lock_guard<std::mutex> guard(mutex_);
        active_.at(reader_id) = epoch_;
    }
    /** @brief 退出读临界区
     * @param reader_id 已进入的合法槽号
     */
    void leave(std::size_t reader_id) {
        std::lock_guard<std::mutex> guard(mutex_);
        active_.at(reader_id) = 0;
    }
    /** @brief 登记旧对象释放函数并推进代次
     * @param reclaim 不可抛异常或重入，所有权交给域
     */
    void retire(std::function<void()> reclaim) {
        std::lock_guard<std::mutex> guard(mutex_);
        retired_.push_back({epoch_++, std::move(reclaim)});
    }
    /** @brief 扫描并释放安全退休对象
     * @return 本次执行 callback 个数
     */
    std::size_t collect() {
        std::lock_guard<std::mutex> guard(mutex_);
        auto minimum = std::numeric_limits<std::uint64_t>::max();
        for (auto epoch : active_)
            if (epoch) minimum = std::min(minimum, epoch);
        std::size_t count = 0;
        for (auto it = retired_.begin(); it != retired_.end();) {
            if (it->first < minimum) {
                it->second();
                it = retired_.erase(it);
                ++count;
            } else
                ++it;
        }
        return count;
    }
    /** @brief 由写者查询退休队列大小
     * @return 尚未释放数量
     */
    std::size_t pending() const {
        std::lock_guard<std::mutex> guard(mutex_);
        return retired_.size();
    }

    /** @brief 所有使用者已退出后执行剩余释放函数。 */
    ~EpochDomain() {
        for (auto& item : retired_) item.second();
    }

   private:
    mutable std::mutex mutex_;
    std::uint64_t epoch_ = 1;
    std::vector<std::uint64_t> active_;
    std::vector<std::pair<std::uint64_t, std::function<void()> > > retired_;
};
}  // namespace daily

#elif LAB_ID == 18
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class RcuMap {
   public:
    /** @brief 建立固定桶与读者槽
     * @param bucket_count 正的 2 次幂
     * @param reader_count 正读者数
     */
    RcuMap(std::size_t bucket_count, std::size_t reader_count) {
        if (!bucket_count || (bucket_count & (bucket_count - 1)) || !reader_count)
            throw std::invalid_argument("map configuration");
        readers_ = reader_count;
        current_ = std::make_shared<const std::map<int, int> >();
    }
    /** @brief 写者复制目标桶并发布
     * @param key 任意 int 键
     * @param value 新值
     */
    void put(int key, int value) {
        std::lock_guard<std::mutex> guard(mutex_);
        auto fresh = std::make_shared<std::map<int, int> >(*current_);
        (*fresh)[key] = value;
        retired_.push_back(current_);
        current_ = fresh;
    }
    /** @brief 写者删除键并发布新桶
     * @param key 待删键
     * @return 原先存在为 true
     */
    bool erase(int key) {
        std::lock_guard<std::mutex> guard(mutex_);
        if (!current_->count(key)) return false;
        auto fresh = std::make_shared<std::map<int, int> >(*current_);
        fresh->erase(key);
        retired_.push_back(current_);
        current_ = fresh;
        return true;
    }
    /** @brief 在受保护临界区复制结果
     * @param reader_id 独占合法槽号
     * @param key 待查键
     * @return 不存在为 nullopt
     */
    std::optional<int> find(std::size_t reader_id, int key) const {
        std::optional<int> result;
        with_value(reader_id, key, [&](const int& value) { result = value; });
        return result;
    }
    /** @brief 在保护范围内调用 callback，异常时也退出
     * @param reader_id 独占合法槽号
     * @param key 待查键
     * @param callback 禁止引用逃逸或重入，同步调用
     * @return 存在并调用为 true
     */
    bool with_value(std::size_t reader_id, int key,
                    const std::function<void(const int&)>& callback) const {
        if (reader_id >= readers_) throw std::out_of_range("reader");
        std::shared_ptr<const std::map<int, int> > snapshot;
        {
            std::lock_guard<std::mutex> guard(mutex_);
            snapshot = current_;
        }
        auto it = snapshot->find(key);
        if (it == snapshot->end()) return false;
        callback(it->second);
        return true;
    }
    /** @brief 写者释放安全退休快照
     * @return 释放数量
     */
    std::size_t collect() {
        std::lock_guard<std::mutex> guard(mutex_);
        std::size_t count = 0;
        for (auto it = retired_.begin(); it != retired_.end();) {
            if (it->use_count() == 1) {
                it = retired_.erase(it);
                ++count;
            } else
                ++it;
        }
        return count;
    }
    /** @brief 写者观察退休积压
     * @return 未释放快照数
     */
    std::size_t pending() const {
        std::lock_guard<std::mutex> guard(mutex_);
        return retired_.size();
    }

   private:
    mutable std::mutex mutex_;
    std::size_t readers_ = 0;
    std::shared_ptr<const std::map<int, int> > current_;
    std::vector<std::shared_ptr<const std::map<int, int> > > retired_;
};
}  // namespace daily

#elif LAB_ID == 19
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class ThreadPool {
   public:
    /** @brief 启动固定 worker
     * @param worker_count 正数量
     */
    explicit ThreadPool(std::size_t worker_count) {
        if (!worker_count) throw std::invalid_argument("workers");
        try {
            for (std::size_t i = 0; i < worker_count; ++i)
                workers_.emplace_back([this] {
                    for (;;) {
                        std::function<void()> task;
                        {
                            std::unique_lock<std::mutex> lock(mutex_);
                            cv_.wait(lock, [&] { return closed_ || !queue_.empty(); });
                            if (queue_.empty()) return;
                            task = std::move(queue_.front());
                            queue_.pop_front();
                        }
                        task();
                    }
                });
        } catch (...) {
            shutdown();
            throw;
        }
    }
    /** @brief 提交可抛异常的任务
     * @param task 可调用对象
     * @return 结果或异常的 future
     */
    std::future<int> submit(std::function<int()> task) {
        auto job = std::make_shared<std::packaged_task<int()> >(std::move(task));
        auto result = job->get_future();
        {
            std::lock_guard<std::mutex> guard(mutex_);
            if (closed_) throw std::runtime_error("closed");
            queue_.push_back([job] { (*job)(); });
        }
        cv_.notify_one();
        return result;
    }
    /** @brief 停止接受新任务，排空并 join
     */
    void shutdown() {
        {
            std::lock_guard<std::mutex> guard(mutex_);
            closed_ = true;
        }
        cv_.notify_all();
        for (auto& worker : workers_)
            if (worker.joinable()) worker.join();
    }

    /** @brief 排空并等待所有 worker。 */
    ~ThreadPool() {
        shutdown();
    }

   private:
    std::mutex mutex_;
    std::condition_variable cv_;
    bool closed_ = false;
    std::deque<std::function<void()> > queue_;
    std::vector<std::thread> workers_;
};
}  // namespace daily

#elif LAB_ID == 20
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class SharedResult {
   public:
    /** @brief 尝试完成为值
     * @param value 结果值
     */
    void set_value(int value) {
        {
            std::lock_guard<std::mutex> guard(mutex_);
            if (ready_) throw std::logic_error("ready");
            value_ = value;
            ready_ = true;
        }
        cv_.notify_all();
    }
    /** @brief 尝试完成为异常
     * @param error 非空异常指针
     */
    void set_exception(std::exception_ptr error) {
        if (!error) throw std::invalid_argument("error");
        {
            std::lock_guard<std::mutex> guard(mutex_);
            if (ready_) throw std::logic_error("ready");
            error_ = error;
            ready_ = true;
        }
        cv_.notify_all();
    }
    /** @brief 等待完成，返回值或重抛异常
     * @return 保存的结果
     */
    int get() const {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [&] { return ready_; });
        if (error_) std::rethrow_exception(error_);
        return value_;
    }

   private:
    mutable std::mutex mutex_;
    mutable std::condition_variable cv_;
    bool ready_ = false;
    int value_ = 0;
    std::exception_ptr error_;
};
}  // namespace daily

#elif LAB_ID == 21
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class TimerHeap {
   public:
    /** @brief 插入或替换定时器
     * @param timer_id 唯一逻辑 id
     * @param deadline_ms 到期逻辑毫秒
     */
    void add(std::uint64_t timer_id, std::uint64_t deadline_ms) {
        timers_[timer_id] = deadline_ms;
    }
    /** @brief 取消尚存定时器
     * @param timer_id 待取消 id
     * @return 存在为 true
     */
    bool cancel(std::uint64_t timer_id) {
        return timers_.erase(timer_id) != 0;
    }
    /** @brief 按到期时间与 id 取出已到期项
     * @param now_ms 当前逻辑毫秒
     * @return 已移除的有序 id 列表
     */
    std::vector<std::uint64_t> pop_due(std::uint64_t now_ms) {
        std::vector<std::pair<std::uint64_t, std::uint64_t> > due;
        for (auto it = timers_.begin(); it != timers_.end();) {
            if (it->second <= now_ms) {
                due.push_back({it->second, it->first});
                it = timers_.erase(it);
            } else
                ++it;
        }
        std::sort(due.begin(), due.end());
        std::vector<std::uint64_t> result;
        for (auto item : due) result.push_back(item.second);
        return result;
    }

   private:
    // ponytail: 行为基线用 O(n) 扫描；正式最小堆练习不能照搬此复杂度。
    std::map<std::uint64_t, std::uint64_t> timers_;
};
}  // namespace daily

#elif LAB_ID == 22
namespace daily {
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class AsyncLogger {
   public:
    /** @brief 启动有界异步消费者
     * @param capacity 正队列容量
     * @param sink 非抛异常、非重入输出函数
     */
    AsyncLogger(std::size_t capacity, std::function<void(int)> sink) {
        if (!capacity) throw std::invalid_argument("capacity");
        capacity_ = capacity;
        sink_ = std::move(sink);
        worker_ = std::thread([this] {
            for (;;) {
                int value;
                {
                    std::unique_lock<std::mutex> lock(mutex_);
                    cv_.wait(lock, [&] { return closed_ || !queue_.empty(); });
                    if (queue_.empty()) return;
                    value = queue_.front();
                    queue_.pop_front();
                    cv_.notify_all();
                }
                sink_(value);
            }
        });
    }
    /** @brief 等待空间并提交日志
     * @param value 整数日志序号
     * @return 接受 true，关闭 false
     */
    bool log(int value) {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [&] { return closed_ || queue_.size() < capacity_; });
        if (closed_) return false;
        queue_.push_back(value);
        cv_.notify_all();
        return true;
    }
    /** @brief 停止接受、排空并等待后台线程退出
     */
    void close() {
        {
            std::lock_guard<std::mutex> guard(mutex_);
            closed_ = true;
        }
        cv_.notify_all();
        if (worker_.joinable()) worker_.join();
    }

    /** @brief 排空并等待后台消费者。 */
    ~AsyncLogger() {
        close();
    }

   private:
    std::mutex mutex_;
    std::condition_variable cv_;
    std::deque<int> queue_;
    std::size_t capacity_ = 0;
    bool closed_ = false;
    std::function<void(int)> sink_;
    std::thread worker_;
};
}  // namespace daily

#elif LAB_ID == 23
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
    if (!data || size != 12 || data[0] != 0xA1 || data[1] != 1 || data[2] != 0 || data[3] != 12)
        return std::nullopt;
    Message m;
    for (int i = 0; i < 4; ++i) {
        m.sequence = m.sequence * 256 + data[4 + i];
        m.price_ticks = m.price_ticks * 256 + data[8 + i];
    }
    return m;
}
}  // namespace daily

#elif LAB_ID == 24
namespace daily {
struct Level {
    std::uint32_t price_ticks{};  ///< 正整数价格档。
    std::uint64_t quantity{};     ///< 该价位聚合数量，存活档必须大于零。
};
/** @brief 本 Lab 的待实现组件；线程与生命周期契约见 README。 */
class OrderBook {
   public:
    /** @brief 覆盖或删除一侧价格档
     * @param is_bid true 为买侧，false 为卖侧
     * @param price_ticks 正整数价格档
     * @param quantity 绝对数量，0 删除
     */
    void set_level(bool is_bid, std::uint32_t price_ticks, std::uint64_t quantity) {
        if (!price_ticks) throw std::invalid_argument("price");
        auto& side = is_bid ? bids_ : asks_;
        if (quantity)
            side[price_ticks] = quantity;
        else
            side.erase(price_ticks);
    }
    /** @brief 返回最高买价档副本
     * @return 无买档为 nullopt
     */
    std::optional<Level> best_bid() const {
        if (bids_.empty()) return std::nullopt;
        auto it = bids_.rbegin();
        return Level{it->first, it->second};
    }
    /** @brief 返回最低卖价档副本
     * @return 无卖档为 nullopt
     */
    std::optional<Level> best_ask() const {
        if (asks_.empty()) return std::nullopt;
        auto it = asks_.begin();
        return Level{it->first, it->second};
    }

   private:
    std::map<std::uint32_t, std::uint64_t> bids_, asks_;
};
}  // namespace daily

#endif

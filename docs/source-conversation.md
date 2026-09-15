# 高性能并发组件手写训练总结

> 主题：量化公司现场面试中的“现场造轮子”、多线程组件、无锁数据结构与高性能系统设计  
> 重点：多读单写哈希表、Epoch-Based Reclamation、RCU、无锁队列、内存回收与每日训练路线

---

## 1. 面试题背景

题目描述大意：

> 实现一个多读单写的哈希表，用 bucket 做哈希分片，并用 epoch-based RCU 实现无锁读取。

它利用了一个很强的约束：

- 多个读线程可以同时查询；
- 永远只有一个写线程；
- 读路径不加 mutex；
- 写线程不直接修改读线程正在访问的对象；
- 被替换的旧对象不能立刻释放，需要等待所有旧读者退出。

更准确的分类是：

```text
Many Readers + Single Writer
MRSW
读优化
mutex-free read path
Epoch-RCU memory reclamation
```

严格来说，“没有 mutex”并不必然意味着整个实现满足形式化的 lock-free 进度保证，因为：

- 内存分配器内部可能加锁；
- 某些原子类型未必是硬件 lock-free；
- epoch 注册过程可能需要重试；
- 单写者模型本身不等于通用 MPMC 无锁容器。

---

# 2. 哈希表总体设计

## 2.1 Bucket 分片

哈希表由固定数量的 bucket 构成：

```cpp
index = hash(key) & (bucket_count - 1);
```

要求 `bucket_count` 是 2 的幂。

每个 bucket 不是直接保存可变链表，而是保存一个指向**不可变快照**的原子指针：

```cpp
struct Entry {
    Key key;
    Value value;
};

struct BucketSnapshot {
    std::vector<Entry> entries;
};

std::atomic<BucketSnapshot*> buckets[N];
```

结构可以理解为：

```text
bucket[0] ──atomic pointer──> Snapshot A
                              [(k1,v1), (k2,v2)]

bucket[1] ──atomic pointer──> Snapshot B
                              [(k3,v3)]
```

快照一旦发布，就不能再修改。

---

## 2.2 读路径

读线程执行：

```text
进入 epoch 读临界区
    ↓
计算 bucket 下标
    ↓
原子读取 snapshot 指针
    ↓
遍历不可变 entries
    ↓
复制结果
    ↓
退出 epoch
```

伪代码：

```cpp
std::optional<Value> find(ReaderToken& token, const Key& key) const {
    ReadGuard guard(*this, token);

    Snapshot* snapshot =
        buckets[index(key)].load(std::memory_order_acquire);

    for (const Entry& entry : snapshot->entries) {
        if (entry.key == key) {
            return entry.value;
        }
    }

    return std::nullopt;
}
```

必须返回 `Value` 的副本，而不能直接返回：

```cpp
const Value&
const Value*
```

原因是读临界区结束后，该 snapshot 可能被写线程回收。

如果 `Value` 很大，可以设计 callback 风格接口：

```cpp
template<class F>
bool with_value(ReaderToken&, const Key&, F&& callback);
```

但要明确规定 callback 不能保存内部引用。

---

## 2.3 写路径

单写线程执行：

```text
读取旧 snapshot
    ↓
复制整个目标 bucket
    ↓
在私有副本中修改
    ↓
原子发布新 snapshot
    ↓
旧 snapshot 进入 retired list
    ↓
经过 grace period 后释放
```

伪代码：

```cpp
bool insert_or_assign(const Key& key, const Value& value) {
    auto& bucket = buckets[index(key)];

    Snapshot* old =
        bucket.load(std::memory_order_acquire);

    auto fresh =
        std::make_unique<Snapshot>(*old);

    // 修改 fresh，不碰 old
    modify(*fresh, key, value);

    Snapshot* replaced =
        bucket.exchange(
            fresh.release(),
            std::memory_order_release);

    retire(replaced);
    return true;
}
```

这里不需要 writer CAS 循环，因为题目明确只有一个写线程，不存在两个 writer 覆盖彼此更新的问题。

---

# 3. 为什么不能立即释放旧快照

错误代码：

```cpp
Snapshot* old = bucket.exchange(new_snapshot);
delete old;
```

可能发生：

```text
Reader                         Writer

old = bucket.load()
                               bucket.store(new_snapshot)
                               delete old

读取 old->entries
     ↑
Use After Free
```

因此逻辑删除和物理释放必须分离：

```text
从 bucket 中替换旧指针
        ≠
立刻 delete 旧对象
```

旧对象要先进入退休队列：

```cpp
struct Retired {
    Snapshot* ptr;
    uint64_t retire_epoch;
};

std::vector<Retired> retired;
```

---

# 4. Epoch-Based Reclamation

## 4.1 基本结构

系统维护：

```cpp
std::atomic<uint64_t> global_epoch;
```

每个读线程有一个槽位：

```cpp
struct ReaderSlot {
    std::atomic<bool> used;
    std::atomic<uint64_t> epoch;
};
```

槽位状态：

```text
INACTIVE / 0   当前不在读临界区
E              当前正在 epoch E 中读取
```

每个读线程启动时注册一次，得到 `ReaderToken`。

---

## 4.2 读线程进入临界区

简化逻辑：

```cpp
uint64_t e = global_epoch.load();
reader_slot.store(e);
```

更稳妥的教学版会进行二次校验：

```cpp
for (;;) {
    uint64_t e =
        global_epoch.load(std::memory_order_seq_cst);

    reader_slot.store(e, std::memory_order_seq_cst);

    if (global_epoch.load(std::memory_order_seq_cst) == e) {
        break;
    }

    reader_slot.store(INACTIVE, std::memory_order_seq_cst);
}
```

退出时：

```cpp
reader_slot.store(INACTIVE, std::memory_order_seq_cst);
```

推荐使用 RAII：

```cpp
ReadGuard guard(map, token);
```

防止异常、提前返回或分支遗漏退出操作。

---

## 4.3 写线程退休对象

写线程先发布新对象，再推进 epoch：

```cpp
bucket.store(new_snapshot, std::memory_order_release);

uint64_t retired_at =
    global_epoch.fetch_add(1, std::memory_order_seq_cst);

retired.push_back({
    old_snapshot,
    retired_at
});
```

核心顺序：

```text
先发布新 snapshot
再推进 global epoch
```

这样进入更高 epoch 的读线程只会看到新对象。

---

## 4.4 回收条件

扫描所有 reader slot，求最小活跃 epoch：

```cpp
uint64_t min_active = INF;

for (const ReaderSlot& slot : slots) {
    uint64_t e = slot.epoch.load();

    if (e != INACTIVE) {
        min_active = std::min(min_active, e);
    }
}
```

旧对象可以释放的条件：

```cpp
retire_epoch < min_active_epoch
```

不能写成：

```cpp
retire_epoch <= min_active_epoch
```

因为处在 epoch `E` 中的读者仍可能持有在 epoch `E` 被替换的对象。

如果当前没有活跃读者，则退休队列里的对象都可以释放。

---

## 4.5 时间线示例

```text
global_epoch = 10

Reader A:
    宣布 epoch 10
    读取旧 Snapshot A

Writer:
    构造 Snapshot B
    发布 B
    将 A 标记为 retired@10
    global_epoch 变成 11

Reader B:
    宣布 epoch 11
    读取 Snapshot B
```

此时：

- Reader A 仍然可以安全访问旧 A；
- Reader B 只会看到新 B；
- 必须等 Reader A 退出后，A 才能释放。

这段等待时间叫做：

```text
grace period
宽限期
```

---

# 5. 内存序选择

教学实现建议先使用：

```cpp
std::memory_order_seq_cst
```

尤其是 epoch 元数据。

原因不是 `seq_cst` 性能最好，而是：

- 更容易解释；
- 更容易证明；
- 更不容易写出隐蔽 UAF；
- 面试时可以先保证正确，再讨论优化。

bucket 指针发布通常可以用：

```cpp
writer: memory_order_release
reader: memory_order_acquire
```

含义是：

- 写线程在发布指针前完成新快照初始化；
- 读线程一旦读到新指针，也能看到完整初始化后的对象。

但不要把所有 `seq_cst` 机械替换为 acquire/release。EBR 的“进入 epoch”协议需要整体重新证明，生产级实现通常还会使用：

- fence；
- 二次检查；
- 三 epoch 轮转；
- 已验证的 EBR/QSBR/RCU 库。

---

# 6. 线性化点与复杂度

## 6.1 线性化点

查找：

```text
读线程对 bucket 指针的原子 load
```

更新、插入、删除：

```text
写线程对 bucket 指针的原子 store/exchange
```

在该点之前，其他线程看到旧版本；在该点之后，看到新版本。

---

## 6.2 时间复杂度

查询：

```text
O(1 + bucket 平均长度)
```

写入、更新、删除：

```text
O(bucket 长度)
```

因为每次写需要复制整个目标 bucket。

当 bucket 数量足够，平均链长较短时，期望仍接近 O(1)。

---

## 6.3 空间复杂度

实际内存包括：

```text
当前快照
+
尚未经过 grace period 的退休快照
```

如果某个 reader 长时间不退出：

- 不会阻塞其他读者；
- 不会阻塞 writer 发布新版本；
- 但会阻止旧对象回收；
- 退休队列可能持续增长。

---

# 7. 该实现的限制

## 7.1 固定 bucket 数量

简单版本不支持在线 resize。

扩容可以再增加一层顶级指针：

```cpp
struct Table {
    size_t bucket_count;
    Bucket* buckets;
};

std::atomic<Table*> current_table;
```

写线程：

1. 构造新 Table；
2. rehash 所有元素；
3. 原子替换 `current_table`；
4. 将旧 Table 交给 epoch 回收。

---

## 7.2 只支持单写线程

若两个 writer 同时执行：

```cpp
old = bucket.load();
fresh = copy(old);
bucket.store(fresh);
```

可能互相覆盖修改。

扩展到多个 writer 的办法：

- 每 bucket 写锁；
- writer CAS 重试；
- 分片 writer；
- 将多个写入来源汇聚到 MPSC queue；
- 由唯一 owner thread 修改数据结构。

高性能系统中经常采用：

```text
多个生产者
    ↓
MPSC command queue
    ↓
唯一 owner writer
    ↓
MRSW 数据结构
```

这种设计通常比通用 MPMC 容器更容易控制尾延迟。

---

## 7.3 频繁内存分配

每次写都进行：

```cpp
new Snapshot
copy entries
delete old later
```

优化方向：

- fixed-size object pool；
- slab allocator；
- arena；
- per-thread cache；
- 批量回收；
- 小对象优化；
- bucket 内部使用固定容量数组。

---

## 7.4 写频率较高时的替代方案

可以改成链式 RCU 节点：

```cpp
struct Node {
    const Key key;
    const Value value;
    std::atomic<Node*> next;
};
```

优点：

- 修改一个节点时不必复制整个 bucket；
- 写放大更低。

缺点：

- 读线程每走一步都需要 atomic load；
- 删除、替换、ABA 和回收证明更复杂；
- 现场手写更容易出错。

推荐学习顺序：

```text
bucket 不可变快照版
    ↓
证明 epoch 回收正确
    ↓
逐节点 RCU 版
    ↓
在线 resize
    ↓
多 writer
```

---

# 8. 面试中应主动说明的问题

| 面试追问 | 回答重点 |
|---|---|
| 为什么不用 CAS？ | 题目保证单 writer，没有 writer-writer 冲突 |
| 为什么不能直接修改 value？ | reader 可能正在读取，会产生 data race |
| 为什么不能立即 delete old？ | reader 可能已拿到旧指针 |
| 查找线性化点？ | bucket 指针的 atomic load |
| 更新线性化点？ | bucket 指针的 atomic store/exchange |
| 为什么返回副本？ | 避免引用逃出 RCU 临界区 |
| ABA 怎么处理？ | 地址只有经过 grace period 后才回收复用；该发布流程也不依赖指针 CAS |
| reader 卡死怎么办？ | 会永久延迟回收，需要线程生命周期管理 |
| 多 writer 怎么做？ | writer lock、CAS、分片，或 MPSC 汇聚到单 owner |
| 怎么减少 new？ | pool、slab、arena、批量 retire |
| 哈希碰撞攻击怎么办？ | 限制链长、换 hash、树化、扩容、开放寻址 |
| 是否真正 lock-free？ | 更准确地说是无锁读路径、单写 RCU 更新；分配器等仍可能阻塞 |

---

# 9. 高性能并发组件 12 周训练路线

建议每周练 6 天，第 7 天只做复盘：

```text
不看资料重写
→ 写并发契约
→ 写不变量
→ 标出线性化点
→ 分析 memory_order
→ 随机对拍
→ ThreadSanitizer
→ benchmark
```

---

## 第 1 周：原子与缓存基础

| 天数 | 组件 |
|---|---|
| D1 | publish/subscribe，acquire-release |
| D2 | CAS counter、atomic min/max |
| D3 | false sharing、cache-line padding、striped counter |
| D4 | TAS、TTAS spinlock、指数退避 |
| D5 | ticket lock |
| D6 | MCS lock |

重点：

- cache coherence；
- 原子 RMW；
- 自旋公平性；
- false sharing；
- backoff。

---

## 第 2 周：同步原语

| 天数 | 组件 |
|---|---|
| D7 | seqlock |
| D8 | RW spinlock |
| D9 | adaptive mutex：spin + `atomic_wait`/futex |
| D10 | semaphore、wait-group |
| D11 | latch、barrier |
| D12 | double-buffer / versioned snapshot |

重点：

- 读多写少；
- 乐观读取；
- 阻塞与自旋的切换；
- 版本号校验。

---

## 第 3 周：环形队列

| 天数 | 组件 |
|---|---|
| D13 | bounded SPSC ring buffer |
| D14 | 可变长 byte ring |
| D15 | intrusive MPSC queue |
| D16 | bounded MPSC ring |
| D17 | sequence-cell bounded MPMC queue |
| D18 | blocking bounded channel + backpressure |

重点：

- head/tail 所有权；
- 满/空判断；
- cache-line 分离；
- sequence number；
- 批量 push/pop。

---

## 第 4 周：高级队列与栈

| 天数 | 组件 |
|---|---|
| D19 | Treiber stack，暂不回收 |
| D20 | Treiber stack + Hazard Pointer |
| D21 | Michael–Scott MPMC queue |
| D22 | Chase–Lev work-stealing deque |
| D23 | Disruptor sequence/barrier |
| D24 | batch mailbox / double-buffer queue |

重点：

- ABA；
- CAS loop；
- helping；
- owner/stealer 不同路径；
- 批处理。

---

## 第 5 周：内存回收

| 天数 | 组件 |
|---|---|
| D25 | tagged pointer + ABA-safe freelist |
| D26 | intrusive reference counting |
| D27 | Hazard Pointer domain |
| D28 | Epoch-Based Reclamation |
| D29 | QSBR |
| D30 | userspace RCU callback / grace period |

重点：

```text
逻辑删除
≠
物理释放
```

必须能解释：

- 对象何时从结构中不可达；
- 谁仍可能持有指针；
- 何时允许复用地址；
- 线程退出和崩溃如何处理。

---

## 第 6 周：并发哈希表

| 天数 | 组件 |
|---|---|
| D31 | sharded-mutex hash map |
| D32 | striped RW-lock map |
| D33 | COW MRSW Epoch-RCU map |
| D34 | linked-node RCU map |
| D35 | fixed-capacity open-addressing concurrent map |
| D36 | top-level RCU resize |

重点：

- 分片；
- 不可变快照；
- tombstone；
- resize；
- key/value 生命周期；
- 负载因子。

---

## 第 7 周：并发索引与过滤器

| 天数 | 组件 |
|---|---|
| D37 | Harris–Michael sorted-list set |
| D38 | concurrent skip list |
| D39 | atomic bitmap / ID allocator |
| D40 | atomic Bloom filter |
| D41 | counting Bloom 或 cuckoo filter |
| D42 | consistent hash + rendezvous hash |

重点：

- 标记删除；
- 有序索引；
- lock-free search；
- bit-level atomic；
- 路由稳定性。

---

## 第 8 周：内存分配器

| 天数 | 组件 |
|---|---|
| D43 | bump arena |
| D44 | fixed-size object pool |
| D45 | slab allocator |
| D46 | per-thread cache + central pool |
| D47 | tagged lock-free freelist allocator |
| D48 | NUMA-sharded pool |

重点：

- 对齐；
- cache locality；
- 跨线程 free；
- 内部碎片；
- NUMA locality；
- 批量申请与释放。

---

## 第 9 周：执行器与调度

| 天数 | 组件 |
|---|---|
| D49 | fixed thread pool |
| D50 | work-stealing thread pool |
| D51 | future/promise shared state |
| D52 | cancellation / stop token |
| D53 | timer min-heap |
| D54 | hierarchical timing wheel |

重点：

- task ownership；
- shutdown；
- 异常传播；
- cancellation race；
- 定时器复杂度。

---

## 第 10 周：I/O 与可观测性

| 天数 | 组件 |
|---|---|
| D55 | per-thread SPSC async logger |
| D56 | lock-free trace ring |
| D57 | per-thread metrics + histogram |
| D58 | zero-copy buffer / slice |
| D59 | epoll reactor + eventfd/MPSC wakeup |
| D60 | token-bucket rate limiter + backpressure |

重点：

- 热路径无分配；
- 日志丢弃策略；
- zero-copy 生命周期；
- reactor 唤醒；
- 批量 syscall；
- 限流精度。

---

## 第 11 周：存储与分布式小组件

| 天数 | 组件 |
|---|---|
| D61 | append-only WAL |
| D62 | group commit |
| D63 | versioned snapshot + delta |
| D64 | request dedup / idempotency table |
| D65 | RCU routing table + freeze/failover |
| D66 | quorum / commit-index tracker |

重点：

- durability；
- fsync batching；
- checkpoint；
- 幂等；
- 版本路由；
- 多数派计算。

---

## 第 12 周：量化与 HFT 专项

| 天数 | 组件 |
|---|---|
| D67 | 二进制行情协议 decoder |
| D68 | sequence gap detector + reorder buffer |
| D69 | snapshot/incremental feed merger |
| D70 | L2/L3 order book |
| D71 | intrusive order list + matching engine |
| D72 | market-data fanout + risk-limit snapshot |

重点：

- 无分配解析；
- sequence gap；
- 增量快照合并；
- 订单簿数据结构；
- 撮合优先级；
- 风控快照；
- 尾延迟。

---

# 10. 最值得练到“闭眼手写”的组件

建议优先达到 30～60 分钟内从空文件写出的水平：

```text
1. TTAS spinlock
2. ticket lock
3. MCS lock
4. seqlock
5. SPSC ring buffer
6. intrusive MPSC queue
7. bounded MPMC queue
8. Treiber stack + Hazard Pointer
9. EBR
10. MRSW RCU hash map
11. Michael–Scott queue
12. Chase–Lev deque
13. fixed-size object pool
14. work-stealing thread pool
15. async logger
```

其中最优先的主线是：

```text
原子内存序
→ SPSC/MPSC/MPMC 队列
→ ABA 与内存回收
→ 并发哈希表
→ 内存池
→ 线程池
→ 行情与订单簿
```

---

# 11. 每个组件的固定验收模板

每次练习至少写出以下内容。

## 11.1 并发契约

明确：

```text
SPSC / MPSC / SPMC / MPMC
有界 / 无界
允许阻塞 / 不允许阻塞
允许失败 / 必须成功
固定线程 / 动态注册线程
```

---

## 11.2 数据所有权

说明：

- 哪个线程能修改哪个字段；
- 哪些字段只读；
- 哪些字段由 producer 拥有；
- 哪些字段由 consumer 拥有；
- 哪些 cache line 需要隔离。

---

## 11.3 不变量

例如 ring buffer：

```text
head 永远不超过 tail
未消费槽位不能被覆盖
未发布槽位不能被读取
sequence number 唯一表示槽位代次
```

例如 RCU：

```text
发布后的 snapshot 不可修改
任何正在读旧对象的 reader 都必须有活跃 epoch
只有经过 grace period 的 retired 对象才能释放
```

---

## 11.4 线性化点

对每个公开操作标出：

```text
push 在哪条原子指令上生效
pop 在哪条原子指令上生效
insert 在哪里生效
erase 在哪里生效
find 观察的是哪个瞬间
```

---

## 11.5 进度保证

明确分类：

- blocking；
- deadlock-free；
- starvation-free；
- obstruction-free；
- lock-free；
- wait-free。

不要仅因为“代码里没有 mutex”就称其为 lock-free。

---

## 11.6 内存序表

为每个原子操作写一张表：

| 操作 | 内存序 | 原因 |
|---|---|---|
| 发布对象指针 | release | 使之前的初始化对 reader 可见 |
| 读取对象指针 | acquire | 观察完整初始化 |
| 私有计数 | relaxed | 不承担跨线程同步 |
| CAS 成功 | acq_rel | 同时读取旧状态并发布新状态 |
| CAS 失败 | relaxed/acquire | 只需要重新读取状态 |
| epoch 教学实现 | seq_cst | 简化全局顺序证明 |

---

# 12. 测试方法

至少分四层。

## 12.1 单线程边界测试

覆盖：

- 空结构；
- 满结构；
- 容量 1；
- 重复插入；
- 删除不存在元素；
- wrap-around；
- overflow；
- 异常安全。

---

## 12.2 与标准容器随机对拍

例如：

```text
自研 map
vs
std::unordered_map + mutex
```

随机生成：

```text
insert
update
erase
find
```

在同一操作序列下比较结果。

---

## 12.3 多线程压力测试

加入随机扰动：

```cpp
std::this_thread::yield();
sleep_for(random_duration);
```

重点构造：

- 高冲突；
- 容量边界；
- 同一个 key 热点竞争；
- 高频 wrap-around；
- reader 长时间停顿；
- producer/consumer 速度极不均衡。

---

## 12.4 Sanitizer

推荐：

```bash
-fsanitize=thread
-fsanitize=address
-fsanitize=undefined
```

注意：

> ThreadSanitizer 只能发现实际执行路径中的数据竞争，不能代替线性化证明和内存回收证明。

---

# 13. 哈希表专项测试

至少加入：

```text
1. constant hash，让所有 key 落入同一个 bucket
2. 同一个 key 高频 update / erase / reinsert
3. reader 故意长时间停在临界区
4. 多 reader 持续注册、注销
5. reader 查询时 writer 高频替换 snapshot
6. Value 复制构造抛异常
7. collect 阈值设为 1，强迫频繁回收
8. bucket 只有 1 个
9. 大量退休对象积压
10. 析构前确保所有 token 和线程退出
```

---

# 14. Benchmark 基线

不要只测自己的实现，至少比较：

```text
std::mutex + std::unordered_map
std::shared_mutex + std::unordered_map
sharded mutex map
MRSW RCU map
```

建议测量：

- 吞吐量；
- 平均延迟；
- P50；
- P95；
- P99；
- P99.9；
- 内存占用；
- 分配次数；
- cache miss；
- 不同读写比例。

典型工作负载：

```text
100% read
99% read / 1% write
90% read / 10% write
50% read / 50% write
单热点 key
均匀随机 key
高碰撞 hash
```

高性能系统尤其要关注尾延迟，而不是只看平均吞吐。

---

# 15. 每日练习建议

每天可以按以下节奏：

```text
20 分钟：写 API、并发契约、不变量
40～90 分钟：不看资料实现
20 分钟：标线性化点和 memory order
30 分钟：单元测试和随机对拍
30 分钟：多线程 stress 与 sanitizer
20 分钟：benchmark
10 分钟：写复盘
```

复盘记录模板：

```markdown
## 组件名称

### 并发模型
SPSC / MPSC / MPMC / MRSW

### API

### 核心不变量

### 线性化点

### 内存序

### 内存回收

### 进度保证

### 已知限制

### 测试结果

### Benchmark

### 下一步优化
```

---

# 16. 最重要的设计思想

高性能并发编程的核心通常不是“尽可能多地使用 CAS”，而是尽量减少共享写入：

```text
单线程所有权
分片
per-thread 数据
批处理
不可变快照
消息传递
读写分离
延迟回收
对象池
NUMA 局部性
```

很多时候，下面这种结构比通用无锁容器更好：

```text
多个生产者
    ↓
每线程本地缓冲
    ↓
SPSC / MPSC 队列
    ↓
唯一 owner thread
    ↓
普通非并发数据结构
```

优点：

- 正确性更容易证明；
- cache locality 更好；
- 更少原子 RMW；
- 更少 cache-line bouncing；
- 尾延迟更稳定；
- 更容易做批处理。

---

# 17. 配套代码

本次对话生成了一个 C++20 教学实现：

```text
mrsw_rcu_hash_map_cow.cpp
```

内容包括：

- reader 注册；
- `ReaderToken`；
- RAII `ReadGuard`；
- bucket 级不可变快照；
- 单写者 insert/update/erase；
- epoch 宣布；
- retired list；
- grace-period 回收；
- 并发 demo。

编译示例：

```bash
g++ -std=c++20 -O2 -pthread -DDEMO \
    mrsw_rcu_hash_map_cow.cpp \
    -o rcu_hash_map_demo
```

Sanitizer 示例：

```bash
g++ -std=c++20 -O1 -g -pthread -DDEMO \
    -fsanitize=thread \
    mrsw_rcu_hash_map_cow.cpp \
    -o rcu_hash_map_tsan
```

---

# 18. 推荐的第一阶段练习顺序

若暂时不准备完整练 72 天，先完成下面 20 项：

```text
01 acquire/release publish-subscribe
02 false sharing benchmark
03 TTAS spinlock
04 ticket lock
05 MCS lock
06 seqlock
07 SPSC ring
08 intrusive MPSC queue
09 bounded MPMC ring
10 Treiber stack
11 ABA tagged pointer
12 Hazard Pointer
13 EBR
14 MRSW RCU hash map
15 Michael–Scott queue
16 Chase–Lev deque
17 fixed-size object pool
18 work-stealing thread pool
19 async logger
20 L2 order book
```

做到每个组件都能回答：

```text
为什么正确？
何时生效？
谁拥有数据？
什么时候能释放？
在什么负载下更快？
在什么负载下反而更慢？
```

这比只记住代码更接近量化公司和高性能基础设施岗位真正考察的能力。

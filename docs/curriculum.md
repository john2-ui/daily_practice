# 核心课程表

每周 4 个新 Lab；第 5 天修错，第 6 天闭卷重写，第 7 天休息。普通题约 90–120 分钟，难题可拆两天。编号代表练习进度，不绑定日期。

前置技能：基本 C++、RAII、容器、引用与指针、std::thread/join。不了解这些时先完成 D00 并用标准库写一个 producer/consumer demo。

| 周 | Lab | 目标 | 分钟 | 前置 |
|---|---|---|---:|---|
| 1 | [D01](../labs/d01_publication/README.md) | 一次性发布与读取 | 90 | 基础 |
| 1 | [D02](../labs/d02_cas_counter/README.md) | CAS 计数器与原子最大值 | 90 | D01 |
| 1 | [D03](../labs/d03_striped_counter/README.md) | 分片计数与 false sharing | 90 | D02 |
| 1 | [D04](../labs/d04_ttas_lock/README.md) | TTAS 自旋锁 | 90 | D02 |
| 2 | [D05](../labs/d05_ticket_lock/README.md) | Ticket 公平锁 | 90 | D04 |
| 2 | [D06](../labs/d06_blocking_mutex/README.md) | 条件变量互斥锁与等待协议 | 90 | D04 |
| 2 | [D07](../labs/d07_semaphore/README.md) | 计数信号量 | 90 | D06 |
| 2 | [D08](../labs/d08_barrier/README.md) | 可复用 Barrier | 120 | D06 |
| 3 | [D09](../labs/d09_versioned_snapshot/README.md) | C++ 合法的版本快照 | 120 | D01, D08 |
| 3 | [D10](../labs/d10_spsc_ring/README.md) | 有界 SPSC 环形队列 | 150 | D01 |
| 3 | [D11](../labs/d11_blocking_channel/README.md) | 有界 Channel 与关闭语义 | 120 | D06, D10 |
| 3 | [D12](../labs/d12_mpmc_ring/README.md) | 有界 MPMC sequence-cell 队列 | 150 | D10 |
| 4 | [D13](../labs/d13_sharded_map/README.md) | 分片 Mutex 哈希表基线 | 120 | D06 |
| 4 | [D14](../labs/d14_bump_arena/README.md) | 对齐 Bump Arena | 90 | D01 |
| 4 | [D15](../labs/d15_object_pool/README.md) | 固定容量 Int 对象池 | 120 | D14 |
| 4 | [D16](../labs/d16_treiber_stack/README.md) | Treiber 栈：推迟回收 | 150 | D02, D15 |
| 5 | [D17](../labs/d17_epoch_domain/README.md) | 固定读者 Epoch 回收域 | 180 | D09, D16 |
| 5 | [D18](../labs/d18_mrsw_rcu_map/README.md) | COW MRSW Epoch-RCU 哈希表 | 240 | D13, D17 |
| 5 | [D19](../labs/d19_thread_pool/README.md) | 固定线程池与 Drain Shutdown | 180 | D11 |
| 5 | [D20](../labs/d20_shared_result/README.md) | 一次性 Future 共享状态 | 120 | D06, D19 |
| 6 | [D21](../labs/d21_timer_heap/README.md) | 可取消定时器最小堆 | 120 | D14 |
| 6 | [D22](../labs/d22_async_logger/README.md) | 异步日志与可观测关闭 | 180 | D11, D19 |
| 6 | [D23](../labs/d23_binary_decoder/README.md) | 无越界二进制行情 Decoder | 90 | D14 |
| 6 | [D24](../labs/d24_l2_order_book/README.md) | 单所有者 L2 订单簿 | 150 | D13, D23 |

## 最短目标路线

若主要目标是附件中的面试题，优先 D01 → D02 → D06 → D09 → D10 → D13 → D14 → D15 → D16 → D17 → D18；仍须具备题面列出的基础。达到 D18 后再扩泛型、动态注册与 resize。

## 每日时间分配

普通日建议：15 分钟写契约，45–60 分钟实现，20 分钟测试与修错，10–15 分钟证明/复盘。性能实验放在通过正确性之后；没有足够时间时移到复盘日。复杂回收和组合组件分成“接口与模型 / 实现与验证”两次练习。

## 周末复盘

从本周随机选一题，不看 solution 重写到临时文件；先口述不变量再打开测试。把最容易遗漏的三个错误和下一次重写日期记入 journal。不要覆盖上一轮的笔记。


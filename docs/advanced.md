# 进阶题单：保留原计划的深度

这些是后续**设计题单**，尚未接入每日自动评分。不要把它们当成已有完整测试的 Lab。核心 24 题通过后，按兴趣选择；每项先补固定 API、生命周期契约、专用 main 和基线，再加入课程清单。

| 项目 | 原总结对应 | 前置 | 建议范围 / 验收重点 |
|---|---|---|---|
| MCS lock | 原 D6 | 新 D04–06 | 2 天：调用者节点生命周期、单节点每线程、后继连接窗口、退出交接 |
| RW lock / adaptive mutex | 原 D8–9 | D06–09 | 2 天：写者优先、饥饿反例；再用 C++20 atomic_wait，futex 另列 Linux 版本 |
| wait-group / latch | 原 D10–11 | D07–08 | 1 天：完成事件、重复等待、禁止 add 与归零的歧义竞争 |
| 受保护 double buffer | 原 D12 | D09、D17 | 2 天：慢读者横跨两次发布的反例与保护协议 |
| 可变长 byte ring | 原 D14 | D10、D23 | 2 天：跨尾部报文、padding marker、半包不发布、长度验证 |
| intrusive MPSC / bounded MPSC | 原 D15–16 | D10–12、D16 | 各 2 天：交换尾指针与链接的间隙、生产者停顿、节点所有权 |
| Hazard Pointer domain | 原 D20、D27 | D16 | 2–3 天：load-protect-recheck、保护槽复用、扫描、退出、对象地址复用 |
| Treiber + HP | 原 D20 | 独立 HP domain | 2 天：真正允许复用与释放；强制地址复用验证 ABA 与 UAF |
| Michael–Scott queue | 原 D21 | HP、D16 | 3 天：dummy node、head/tail helping、最后元素、延迟回收 |
| Chase–Lev deque | 原 D22 | D12、HP/EBR | 3–4 天：最后元素竞争、owner 与 thief 不对称、旧数组回收 |
| Disruptor / batch mailbox | 原 D23–24 | D10–12 | 各 2 天：慢消费者 gating、多消费者依赖图、批次边界 |
| tagged pointer / intrusive refcount | 原 D25–26 | D16、HP | 各 2 天：位宽/对齐/tag 回绕；不能从不受保护裸指针安全“补加引用” |
| QSBR / RCU callbacks | 原 D29–30 | D17–18 | 2–3 天：静止点协议、线程注销、宽限期、回调线程和重入 |
| striped RW map | 原 D32 | D13 | 1–2 天：热点、锁粒度、写者饥饿、与普通 mutex 对比 |
| 泛型 MRSW RCU map | 原 D33 / 专项测试 | D18 | 2 天：Value 复制抛异常、快照分配失败、读 token 生命周期 |
| linked-node RCU / open addressing | 原 D34–35 | D18、HP | 各 3 天：删除链、tombstone、饱和、版本与探测终止 |
| top-level resize | 原 D36 | D18、泛型 map | 3 天：发布新表、旧表和 bucket 的嵌套回收、读者跨 resize |
| Harris–Michael list / skip list | 原 D37–38 | HP、MS queue | 3–5 天：逻辑标记、物理摘链、helping、多层节点生命周期 |
| atomic bitmap / Bloom filter | 原 D39–40 | D02–03 | 各 1–2 天：ID 回收与重复分配、误报率、无假阴性的范围 |
| counting Bloom / cuckoo filter | 原 D41 | Bloom filter | 2–3 天：计数饱和、删除前置条件、搬迁失败与并发协议 |
| consistent / rendezvous hash | 原 D42 | D13 | 1–2 天：分布偏差、节点增删迁移率、确定性 tie-break |
| slab / thread cache / central pool | 原 D45–46 | D14–15 | 3 天：跨线程 free、对象析构、空 slab、批量归还 |
| lock-free freelist allocator | 原 D47 | HP、tagged pointer | 3 天：保护对象存活、地址复用、容量耗尽，不能只套 CAS |
| NUMA pool | 原 D48 | 分片池、硬件条件 | 3 天：实际 NUMA 机器、绑核/first-touch、远端释放；缺硬件时仅设计 |
| work-stealing executor | 原 D50 | D19、Chase–Lev | 4 天：任务所有权、idle 唤醒、异常、取消与 drain shutdown |
| cancellation / stop token | 原 D52 | D19–20 | 2 天：取消发生在入队/开始/完成的三个窗口；C++20 扩展 |
| hierarchical timing wheel | 原 D54 | D21 | 2–3 天：粒度、跨层迁移、远期任务、回绕、同 tick 顺序 |
| per-thread SPSC logger / trace ring | 原 D55–56 | D10、D22 | 2 天：慢 sink、丢弃策略、批量、退出排空和丢弃计数 |
| metrics / histogram | 原 D57 | D03 | 2 天：采样与合并、桶边界、溢出、P99 定义与样本数 |
| zero-copy buffer / slice | 原 D58 | D14–15 | 2 天：借用/拥有关系、跨线程释放与越界 slice |
| epoll reactor / eventfd | 原 D59 | D11、D19 | 3 天：Linux 就绪语义、边沿/水平触发、唤醒合并、关闭 fd 竞争 |
| token bucket / backpressure | 原 D60 | D11、D21 | 2 天：虚拟时钟、整数精度、突发容量、停顿恢复 |
| WAL / group commit | 原 D61–62 | 文件 I/O 基础 | 3–5 天：部分写、校验、故障注入、fsync 承诺和恢复；不是并发基础一日题 |
| snapshot + delta / dedup | 原 D63–64 | D21、D23 | 2–3 天：版本连续性、过期、重复请求、不完整恢复 |
| routing freeze/failover / quorum tracker | 原 D65–66 | D18、故障模型 | 3 天：明确任期和故障假设；小 tracker 不能冒充完整共识算法 |
| gap detector / feed merger | 原 D68–69 | D23–24 | 2–3 天：乱序、丢包、重复、快照切换与恢复状态机 |
| L3 order book / matching engine | 原 D70–71 | D24 | 3–5 天：order id、部分撤单、时间优先、整数溢出、确定性回放 |
| market-data fanout + risk snapshot | 原 D72 | D18、D22–24 | 3 天：慢消费者、版本可见性、快照一致性、无分配热路径 |

原 D1–5、D7、D10–13、D17–19、D28、D31、D33、D43–44、D49、D51、D53、D55、D67、D70 的基础部分已由核心课覆盖或缩小范围重构；这里的编号对照不意味着两个课程的 API 一一相同。

## 新增进阶验收工具

- **小历史线性化检查**：2–3 线程、每线程 2–3 操作，记录调用/返回区间；按实时先后约束枚举顺序，对照串行模型。限制状态空间，避免把随机串行对拍误称线性化检查。
- **弱内存模型检查**：选一个最小发布或回收协议，用可验证工具建模；先确认工具的内存模型和支持范围，独立于压力测试。
- **故障注入**：回收阈值 1、停顿线程、分配失败、异常 callback、强制地址复用；每项必须有确定断言。

这些工具尚未实现；当前核心报告不会宣称已通过它们。

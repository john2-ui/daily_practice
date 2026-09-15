# 性能实验

## 已接好的配对基准

```bash
make bench DAY=10
python3 tools/lab.py bench 13 --iterations 100000 --repeats 7
```

| Lab | 工作负载 | 标准库行为基线 |
|---|---|---|
| D03 | 4 线程独占槽递增 | 一把 mutex 保护槽数组 |
| D04/05/06 | 4 线程对同一计数加锁递增 | std::mutex |
| D10 | 1 producer / 1 consumer，容量 1024 | mutex + deque |
| D12 | 4 producers / 4 consumers，容量 1024 | mutex + deque |
| D13 | 4 readers，预填 256 键，100% read | 单 mutex + std::map |
| D18 | 同一只读负载，固定 reader_id | mutex 获取 shared_ptr 不可变快照 |

Map 基线故意是易验证的标准库模型，不宣称穷尽最优标准库方案。完整 map 对比请另加入 `unordered_map + mutex`、`shared_mutex`、D13 分片实现，保持 hash、键集、读写比一致。D18 基准未测写入、回收积压或动态注册。

先跑两方四组 release 正确性测试，失败就停止。基准是 `-O2` 构建；每方预热一次，然后交替 A/B 顺序重复，保留全部原始样本，汇报中位数与范围。线程提前创建；计时包含启动同步、完成协调和 join，校验结果在计时后。小批次容易被协调开销主导。

报告的 `operations` 是完成 API 操作数：锁按一组 lock+increment+unlock 计 1；队列 enqueue、dequeue 各计 1，失败重试不计成功操作。吞吐可以用 `operations * 1e9 / elapsed_ns` 计算。

## False sharing 的可复现实验

D03 先实现相邻原子槽并记录报告；只添加 `alignas(64)`，重新记录。64 字节是此实验布局假设，不是 C++ 保证的缓存线大小。核数、线程迁移、频率和内存布局都影响结果，不要求 padded 一定更快。

## 每日实验模板

```text
假设：什么共享访问可能是瓶颈？
基线与版本：Git 状态 / 源码哈希 / 编译器 / flags
机器与负载：CPU / 核数 / 线程数 / 容量 / 数据分布 / 读写比
单一变更：本次只修改什么？
正确性：同一组测试 + 独立 Sanitizer 结果
样本：预热、重复次数、原始耗时、checksum、失败操作数
结果：中位数 / 波动范围 / 吞吐变化
解释：何时更快，何时更慢，还有哪些混杂因素？
```

不要在 Sanitizer 下的耗时与 release 基线直接比较，也不要只留最好一次。共享机器上跑分波动不是算法退化的充分证据；MIT 的 [Lock Lab](https://pdos.csail.mit.edu/6.1810/2025/labs/lock.html) 也专门提示使用空闲多核机器评估竞争。

## 尾延迟要另采样

当前工具测批次总耗时，**没有逐操作 P50/P95/P99/P99.9**。不能把 5 次总耗时的最大值称为 P99 延迟。

研究尾延迟时另记录每次操作开始与结束时间（考虑时钟开销和采样影响），注明样本数、预热、采样比例、重试是否计入、直方图桶和百分位算法。带排队系统要区分服务时间与端到端等待，说明开环/闭环负载和 coordinated omission。至少保留原始数据或直方图，才能支持结论。

不设置跨机器绝对性能评分；自动评分检验正确性，优化质量由实验与口述验收决定。

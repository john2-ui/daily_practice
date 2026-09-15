# D02 · CAS 计数器与原子最大值

- 前置：D01
- 建议时间：90 分钟；超过 120 分钟可拆为实现日与验证日。
- 实现文件：`solution.hpp`；可添加私有字段、辅助方法、析构和必要头文件，保持公共 API 不变。

## 必须满足的契约

MPMC。Counter 初始值 0，add(delta) 返回更新前的值，delta >= 0，测试总和不超过 int64_t。AtomicMax 初始值 INT64_MIN，update(value) 单调取最大。核心要求使用 compare_exchange 循环，不能用锁或 fetch_add 替代练习。

## 每日步骤

1. 在 `notes.md` 写所有权、并发模型、空/满/关闭行为和不变量。
2. 不看答案实现；困难时 `make hint DAY=02 LEVEL=1`，最多逐级到 3。
3. `make test DAY=02` 快速反馈，再 `make grade DAY=02` 做完整验证。
4. 读 `main.cpp` 指向的测试：basic、edge、model、stress；model 是固定种子的串行参考模型/状态机校验，stress 才是并发或大样本检验。
5. `make prompt DAY=02` 生成 AI 复查材料；完成口述证明与复盘。

## 测试边界

所有测试公开，评分用于自学。没有通用静态工具能够证明你使用了题目要求的算法；禁止替代的算法、线性化点、进度保证、复杂度和内存序由人工/AI 检查。测试通过不能替代这部分验收。
测试允许的输入与并发模型以本页为准；没有声明支持的操作应先扩展契约与测试。

## 可选扩展

增加 AtomicMin，并与 fetch_add 基线比较；不以跑分更高作为通过条件。

## 交付

- 公共 API 实现与必要注释；不修改测试或降低断言来通过评分。
- `notes.md` 中的推理、失败种子、Sanitizer 状态、使用提示级别。
- 一条可复现实验；性能没有统一机器阈值，参考 `docs/benchmark.md`。

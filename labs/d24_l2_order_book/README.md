# D24 · 单所有者 L2 订单簿

- 前置：D13, D23
- 建议时间：150 分钟；超过 120 分钟可拆为实现日与验证日。
- 实现文件：`solution.hpp`；可添加私有字段、辅助方法、析构和必要头文件，保持公共 API 不变。

## 必须满足的契约

单线程 owner 更新聚合价格档。set_level(is_bid, price_ticks, quantity) 为绝对数量覆盖，不是增量；quantity=0 删除。price_ticks>0，否则 invalid_argument，quantity 为 uint64_t。best_bid 为最高买价，best_ask 为最低卖价；空侧 nullopt。允许交叉盘口，不做撮合、成交或自动删除另一侧。

## 每日步骤

1. 在 `notes.md` 写所有权、并发模型、空/满/关闭行为和不变量。
2. 不看答案实现；困难时 `make hint DAY=24 LEVEL=1`，最多逐级到 3。
3. `make test DAY=24` 快速反馈，再 `make grade DAY=24` 做完整验证。
4. 读 `main.cpp` 指向的测试：basic、edge、model、stress；model 是固定种子的串行参考模型/状态机校验，stress 才是并发或大样本检验。
5. `make prompt DAY=24` 生成 AI 复查材料；完成口述证明与复盘。

## 测试边界

所有测试公开，评分用于自学。没有通用静态工具能够证明你使用了题目要求的算法；禁止替代的算法、线性化点、进度保证、复杂度和内存序由人工/AI 检查。测试通过不能替代这部分验收。
测试允许的输入与并发模型以本页为准；没有声明支持的操作应先扩展契约与测试。

## 可选扩展

独立实现增量/快照合并、L3 order id 与时间优先；先定义协议和恢复状态机。

## 交付

- 公共 API 实现与必要注释；不修改测试或降低断言来通过评分。
- `notes.md` 中的推理、失败种子、Sanitizer 状态、使用提示级别。
- 一条可复现实验；性能没有统一机器阈值，参考 `docs/benchmark.md`。

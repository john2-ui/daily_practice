# D17 · 固定读者 Epoch 回收域

- 前置：D09, D16
- 建议时间：180 分钟；超过 120 分钟可拆为实现日与验证日。
- 实现文件：`solution.hpp`；可添加私有字段、辅助方法、析构和必要头文件，保持公共 API 不变。

## 必须满足的契约

固定 reader_count > 0，否则 invalid_argument。每个 reader_id 由唯一线程拥有，不嵌套 enter/leave，id 超界抛 out_of_range。仅单写者 retire/collect/pending；enter 宣布并校验 epoch，leave 撤销。retire(callback) 在发布新对象之后调用并推进 epoch；callback 不抛异常、不重入、恰好执行一次。collect 回收 retire_epoch 严格小于所有活跃 epoch 的对象，返回本次个数；无活跃读者时全回收。析构前所有读者退出，析构清理剩余 callback。 核心练习假设 uint64_t epoch 不回绕且退休记录分配成功；相关恢复策略作为进阶验证。

## 每日步骤

1. 在 `notes.md` 写所有权、并发模型、空/满/关闭行为和不变量。
2. 不看答案实现；困难时 `make hint DAY=17 LEVEL=1`，最多逐级到 3。
3. `make test DAY=17` 快速反馈，再 `make grade DAY=17` 做完整验证。
4. 读 `main.cpp` 指向的测试：basic、edge、model、stress；model 是固定种子的串行参考模型/状态机校验，stress 才是并发或大样本检验。
5. `make prompt DAY=17` 生成 AI 复查材料；完成口述证明与复盘。

## 测试边界

所有测试公开，评分用于自学。没有通用静态工具能够证明你使用了题目要求的算法；禁止替代的算法、线性化点、进度保证、复杂度和内存序由人工/AI 检查。测试通过不能替代这部分验收。
测试允许的输入与并发模型以本页为准；没有声明支持的操作应先扩展契约与测试。

## 可选扩展

增加不可复制 ReadGuard，异常退出测试、动态槽注册与泄漏检测；拆成第二天完成，不强求 60 分钟。

## 交付

- 公共 API 实现与必要注释；不修改测试或降低断言来通过评分。
- `notes.md` 中的推理、失败种子、Sanitizer 状态、使用提示级别。
- 一条可复现实验；性能没有统一机器阈值，参考 `docs/benchmark.md`。

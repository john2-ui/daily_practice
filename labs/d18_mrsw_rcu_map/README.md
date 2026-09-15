# D18 · COW MRSW Epoch-RCU 哈希表

- 前置：D13, D17
- 建议时间：240 分钟；超过 120 分钟可拆为实现日与验证日。
- 实现文件：`solution.hpp`；可添加私有字段、辅助方法、析构和必要头文件，保持公共 API 不变。

## 必须满足的契约

MRSW，单写者 put/erase/collect/pending；固定 bucket_count 为正的 2 次幂，reader_count > 0，非法构造抛 invalid_argument。find(reader_id,key) 返回副本；with_value 在读临界区内调用 callback(const int&)，不存在不调用并返回 false，callback 可抛异常但不能保留引用/嵌套读。固定 reader_id 独占；无 mutex 的读路径。旧 bucket 快照退出全部旧读者后才释放。析构前读者和写者全部结束。必须按 D17 协议或复用自己的 D17 实现，默认全部相关原子使用 seq_cst，优化需独立证明。

## 每日步骤

1. 在 `notes.md` 写所有权、并发模型、空/满/关闭行为和不变量。
2. 不看答案实现；困难时 `make hint DAY=18 LEVEL=1`，最多逐级到 3。
3. `make test DAY=18` 快速反馈，再 `make grade DAY=18` 做完整验证。
4. 读 `main.cpp` 指向的测试：basic、edge、model、stress；model 是固定种子的串行参考模型/状态机校验，stress 才是并发或大样本检验。
5. `make prompt DAY=18` 生成 AI 复查材料；完成口述证明与复盘。

## 测试边界

所有测试公开，评分用于自学。没有通用静态工具能够证明你使用了题目要求的算法；禁止替代的算法、线性化点、进度保证、复杂度和内存序由人工/AI 检查。测试通过不能替代这部分验收。
测试允许的输入与并发模型以本页为准；没有声明支持的操作应先扩展契约与测试。

## 可选扩展

增加模板 Value 抛复制异常、动态注册、在线扩容；每项单独开 Lab，完成前不宣称支持。

## 交付

- 公共 API 实现与必要注释；不修改测试或降低断言来通过评分。
- `notes.md` 中的推理、失败种子、Sanitizer 状态、使用提示级别。
- 一条可复现实验；性能没有统一机器阈值，参考 `docs/benchmark.md`。

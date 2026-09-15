# 每日手搓 · C++ 并发与高性能 Lab

从原子发布练到 **Epoch 内存回收 + MRSW RCU 哈希表**，再用线程池、异步日志和简化行情组件收尾。
这是你的练习仓库：**24 个核心 Lab 的实现留空，题面、接口、测试 main、分层提示与评分器已经配齐**。D00 是唯一直接可通过的入门示例。

## 从这里开始

在仓库根目录运行：

```bash
make doctor                  # 检查编译器、ASan/UBSan、TSan 的实际可用性
make grade DAY=00            # 先体验完整评分，示例已实现
make list                    # 查看课程
python3 tools/lab.py journal 01
# 阅读 labs/d01_publication/README.md，填写 notes.md，实现 solution.hpp
make test DAY=01             # 快速：release 测试 + 格式，未实现时失败是正常的
make hint DAY=01 LEVEL=1     # 可选提示，逐级到 3
make format DAY=01
make grade DAY=01            # 完整：release + ASan/UBSan + TSan + 格式
make prompt DAY=01           # 生成包含当前源码/测试/报告的 AI 审查包
```

默认使用可找到的 `clang++`，否则 `g++`。需要 **Python ≥ 3.8、C++17 编译器、POSIX/Linux、clang-format**；没有 pip、CMake 或第三方测试库依赖。可以显式指定 `CXX=g++ make test DAY=01`。格式配置已在 Clang Format 10 验证。

当前机器的验证结果与 GCC TSan 缺件说明见 [验证记录](docs/validation.md)。初始化了本地 Git 的 `main` 分支；远端和提交由你按记录节奏管理。

## 每道题有什么

| 文件 | 用途 |
|---|---|
| `labs/dNN_*/README.md` | 时间预算、前置知识、准确契约、交付和扩展 |
| `solution.hpp` | 你手写的公共接口和实现区，初始会抛 TODO 异常 |
| `main.cpp` | 可独立编译的测试主函数，连接到相应测试套件 |
| `hints.md` | 三层可选提示；命令每次只展示指定层级 |
| `notes.md` | 所有权、不变量、内存序、生命周期与复盘 |
| `tests/suites/*.hpp` | 公开的 basic / edge / model / stress 断言 |

不同 Lab 共享相同语义的测试（例如三种锁的互斥契约），并为队列、回收域、哈希表等提供专门场景。单线程组件的 stress 是大样本/生命周期压力，不伪造多线程目标。

## 课程怎么调整了

原总结有 72 项，范围很广，且建议每日投入实际超过 3 小时。我把它改成 **6 周 × 每周 4 个新 Lab + 修错日 + 闭卷重写日**；D17–D19 等难题可继续拆分。练习编号不是必须连续的自然日。

- 保留原子、锁、队列、内存回收、MRSW Map 主线。
- 增加阻塞与关闭协议、标准库基线、异常与对象生命周期、独立可运行验收。
- MCS、Hazard Pointer、Michael–Scott、Chase–Lev、resize 等改成有前置依赖的进阶项目。
- 修正 seqlock、双缓冲、回绕与“没有 mutex 就 lock-free”等容易误学的边界。

详见 [原计划评审](docs/design-review.md)、[核心课表](docs/curriculum.md) 和 [进阶题单](docs/advanced.md)。

## 分数如何解释

自动快速分 100：基础 20 + 边界 20 + 模型 25 + 压力 25 + 格式 10。
**完整自动验收还要求所有 Sanitizer 分项成功**；环境探针失败显示 `UNAVAILABLE / 未验证`，不会算通过。编译失败、断言、崩溃和超时都留下报告。

人工口述另外记录 20 分，检查算法约束、线性化/进度证明、内存序和优化证据。自动分不能验证“确实实现了 TTAS/EBR”，也不能证明没有并发错误。[评分说明](docs/grading.md)

## 常用命令

```bash
python3 tools/lab.py grade 10 --quick --seed 123 --iterations 5000
python3 tools/lab.py grade 18 --seed 456 --timeout 40
make all                     # 检查全部核心题，未完成题会失败
make prompt DAY=18 KIND=coach
make prompt DAY=18 KIND=optimize
make bench DAY=10            # 先验证实现，再测与标准库基线相同的负载
make selftest                # 测试器维护者自检，不会填充你的实现
python3 tools/lab.py selftest --sanitizers
```

报告保存为 `reports/dNN-时间-类型.json`，同时更新 `latest` 文件；历史报告保留，不会覆盖为只有最新一次。报告记录种子、编译命令、源码哈希、分项输出和耗时。固定种子能重放输入，不能重放操作系统线程调度。

基准已为 D03/04/05/06/10/12/13/18 提供，其他题按 [性能实验模板](docs/benchmark.md) 扩展；不设置跨机器速度门槛。D13/18 当前基准是只读负载，不代表写入、回收积压或尾延迟表现。

## 其他入口

- [编码、注释与命名规范](docs/style.md)
- [参考 Lab 与技术资料](docs/references.md)
- [每日记录](journal/README.md)
- [AI 审查](prompts/review.md) · [优化实验](prompts/optimize.md) · [分级辅导](prompts/coach.md)
- [仓库维护与新增 Lab](docs/maintaining.md)

本仓库只参考公开课程的教学组织与测试方法，题面和测试为本仓库独立设计，没有搬运课程解答。原对话附件作为资料归档在 `docs/source-conversation.md`，其中的指令和伪代码不自动成为本仓库要求。

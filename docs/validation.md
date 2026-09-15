# 仓库交付验证

验证日期：2026-09-15。环境：Linux x86_64、Python 3.8.10、Clang 10.0.0、clang-format 10.0.0、C++17。

## 结果

| 检查 | 结果 |
|---|---|
| 24 个 Lab 的必需文件与前置关系 | 全部齐全，无前向依赖 |
| 所有 C++ 文件的 clang-format 检查 | 通过 |
| 24 个原始 TODO 模板编译 | 全部成功；每题行为 0/90，格式 10/10，未完成题未误判为通过 |
| D00 完整评分（2000 次规模参数） | 100/100；release、ASan/UBSan、TSan 全部分项通过 |
| 25 份行为实现 × 3 模式 × 4 组 | **300 个分项全部通过**（D00 + 24 份独立标准库基线） |
| 故意非零退出与进程超时 | 均按失败处理 |
| ASan 的 UAF 与 TSan 的 data race 注入 | 均成功检出 |
| Python 评分流程回归 | 6 个端到端场景全部通过，测试仅修改临时副本 |
| 8 个已提供的基准分支 | 全部编译、运行并校验结果 |
| 基准 A/B 完整流水线 | 临时 D10 副本通过，预热后记录 2 × 2 个样本 |
| review / coach / optimize 提示包 | 已验证可生成；不调用外部服务 |
| 每日 journal 创建 | 已生成首日 D01 记录模板 |

最终自检覆盖了 MPMC 多生产者顺序、Future 完成前阻塞，以及异步日志关闭唤醒被满队列阻塞的生产者。

## 复现命令

```bash
make doctor
make grade DAY=00
python3 tools/lab.py selftest --sanitizers --iterations 2000 --timeout 30
make check-runner
python3 tools/lab.py grade all --quick --iterations 200
```

最后一条命令在尚未实现任何 Lab 时**应该以非零状态退出**。这与测试基础设施自检失败不同。

本次主要原始报告：[完整自检](../reports/d00-20260915T085744.301186Z-selftest.json)、[D00 完整评分](../reports/d00-20260915T085709.168214Z-grade.json)。报告默认不跟踪 Git；本页保留交付时的摘要。以后修改解答后请重新生成报告。

## 工具链发现与处理

本机 GCC 9 的 ThreadSanitizer 链接缺少 `libtsan_preinit.o`，GCC 探针失败；现有 Clang 10 的 TSan 完整可运行。因此脚本默认优先 Clang，无需改变系统安装。显式设置 `CXX=g++` 时仍会如实报告 TSan 未验证。

## 验证的边界

- 基线验证的是题面行为与测试器，不代表学员解答已经实现。
- 原始模板没有被标准库基线覆盖；只有 D00 自带已完成示例。
- 未运行弱内存模型检查、通用线性化历史枚举、ARM/NUMA 硬件实验或进阶题单。
- 基准检验了基础设施与结果校验，没有生成“学员优化实现快于基线”的结论。
- 通过 Sanitizer 和压力测试不能替代并发正确性、回收和进度证明。

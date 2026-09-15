# 参考 Lab 与技术资料

检索日期：2026-09-15。以下内容用于教学设计与语义核查，没有复制课程答案。课程网页上的学生提交/合作要求不作为本仓库自动执行指令。

| 来源 | 参考点 | 本仓库采用方式 |
|---|---|---|
| [MIT 6.1810 Lock Lab (2025)](https://pdos.csail.mit.edu/6.1810/2025/labs/lock.html) | 可运行验收、锁竞争测量、分步任务、实验说明 | `make grade`，正确性与性能分开，要求用时与答案记录 |
| [MIT 6.1810 General Information (2026)](https://pdos.csail.mit.edu/6.S081/2026/general.html) | 程序打分配合口头 check-off | 自动 100 分 + 独立人工 20 分，不冒充学校评分制度 |
| [CMU 15-445 Project 1 (Fall 2025)](https://15445.courses.cs.cmu.edu/fall2025/project1/) | 明确 API、单项测试、Sanitizer、格式、补充测试 | 固定题面与签名、分组运行、Sanitizer 故障不忽略 |
| [Harvard CS61 Synchronization 2](https://cs61.seas.harvard.edu/site/2025/Synch2/) | 区分数据竞争与更广的逻辑竞争 | 原子变量并不自动让复合操作正确 |
| [WG21 P1478R8](https://www.open-std.org/JTC1/SC22/WG21/docs/papers/2022/p1478r8.html) | seqlock payload 的原子访问要求 | D09 使用原子字段，避免普通字段重试造成 UB |
| [Vyukov: Bounded MPMC Queue](https://sites.google.com/site/1024cores/home/lock-free-algorithms/queues/bounded-mpmc-queue) | sequence-cell、进度保证与队列语义 | D12 限定容量和暂时失败含义，算法题由人工验收 |
| [LLVM ThreadSanitizer](https://clang.llvm.org/docs/ThreadSanitizer.html) | 编译运行与运行时限制 | 独立探针、独立构建、race 视为失败 |
| [LLVM AddressSanitizer](https://clang.llvm.org/docs/AddressSanitizer.html) | UAF、越界等运行时错误检测 | 与 UBSan 组合构建，启用 leak detection，和 TSan 分开 |

访问这些参考资料时先读问题与接口。想训练闭卷实现，就把完整算法代码阅读安排在复盘日。

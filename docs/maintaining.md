# 维护测试与增加 Lab

## 仓库结构

```text
labs.json                  课程元数据，固定编号、目录、提示、前置
labs/dNN_*/solution.hpp     学员实现
labs/dNN_*/main.cpp         solution + 专门 suite + 公共 main
include/lab_headers.hpp     标准库头和 TODO 异常
tests/suites/*.hpp         各题公开断言
tests/support/check.hpp    常开 CHECK、线程错误传播
tests/support/test_main.hpp 分项进程入口
tests/support/oracles.hpp  测试维护用标准库行为模型
tests/benchmark.cpp        已接入的配对基准
tools/lab.py               编译、环境探针、限时、评分、提示与报告
```

## 新增一题

1. 先决定必修范围和契约；普通题控制在 90–120 分钟，复杂题拆分。
2. 增加题面、可编译 TODO 接口、三级提示、notes 和 main；公共 API 留下参数与生命周期说明。
3. 新增专门 suite 的 `basic()`、`edge()`、`model()`、`stress()`。复用测试必须确实有相同外部语义。
4. 为 suite 提供独立的标准库行为模型；不要把被测算法复制一份当“模型”。
5. 更新 `labs.json` 与课程表。加入真正支持的 benchmark 时同时更新支持列表与文档。
6. 运行 `python3 tools/lab.py selftest --sanitizers`。学生 TODO 应失败，基线应通过，故意错误应该被断言捕获。

修改 Python 评分流程后再运行 `make check-runner`，覆盖完整示例、未完成代码、错误计数器、编译失败、旧报告、缺失 Sanitizer、超时和基准流水线。这组检查只修改临时仓库副本。

## 单独编译主函数

所有命令从仓库根运行。以 D01 为例：

```bash
mkdir -p build/manual
clang++ -std=c++17 -O2 -pthread -Wall -Wextra -Wpedantic -Werror \
  -DLAB_ID=1 -Iinclude -Itests/support -Itests/suites \
  labs/d01_publication/main.cpp -o build/manual/d01
./build/manual/d01 basic 42 2000
```

main 参数为 `case seed iterations`；case 是 basic / edge / model / stress。手工运行没有 Python 的超时保护，卡住时需要自己终止。

## 测试设计注意

- 不在 release 使用会被 NDEBUG 擦掉的 assert。
- 对 blocking API 加入关闭、等待、唤醒与排空验证；避免用偶然 sleep 替代同步协议。
- 负向等待测试用短超时观察“不应该提前返回”；这不是吞吐或严格调度公平性测试。
- 捕获 worker 异常并 join；在依赖线程失败后可能死锁的测试，由外部进程超时终止。
- 队列验证范围、重复和丢失，不能只校验求和（重复与丢失可能抵消）。
- 模型与 stress 不能跨越题面前置条件，例如 D16 不重新 push 已 pop 的节点。
- 新增的断言也需要能通过的基线和会失败的反例，避免让“测试更严格”变成“要求不可能的语义”。

## 建议 Git 记录方式

```bash
git status
# 选择当天实现、notes 与 journal，按需保留报告
git add labs/d01_publication journal
# 在确认内容后由练习者自行提交，例如：
git commit -m "feat(lab01): 完成一次性原子发布练习"
```

第一次提交前请把仓库基础设施也纳入跟踪。脚本不会自动提交、推送或配置远端。

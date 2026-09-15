# C++ 代码格式与命名

## 自动要求

- C++17；用标准头文件，练习初期可复用 `include/lab_headers.hpp`。
- UTF-8、LF、末尾换行、4 空格缩进、100 列；以 `.clang-format` 为准。
- 编译带 `-Wall -Wextra -Wpedantic -Werror`，不通过关闭警告逃避错误。
- `make format DAY=NN` 格式化本题头文件和 main；格式检查 10 分。固定测试入口不要随意调整 include 顺序，格式配置保留 include 分组。
- 学员实现可增加本题目录内的辅助头文件；默认是 header-only，另加 `.cpp` 时需先扩展构建器与题目契约。

## 命名规范（人工 / AI 复查）

| 对象 | 规则 | 示例 |
|---|---|---|
| 类型、类、结构体 | PascalCase | `ReaderToken`, `BucketSnapshot` |
| 函数 / 方法 | snake_case，动作明确 | `try_push`, `insert_or_assign`, `collect` |
| 普通变量 / 参数 | snake_case | `reader_id`, `bucket_count`, `retire_epoch` |
| 私有数据成员 | snake_case + 尾下划线 | `global_epoch_`, `retired_` |
| 常量 | `k` + PascalCase | `kInactiveEpoch`, `kCacheLineBytes` |
| 命名空间 | 小写 | `daily` |
| 模板参数 | PascalCase，表达角色 | `Value`, `Hash`, `Reclaim` |
| 宏 | 只限必要的测试/平台宏，全大写 | `LAB_ID`, `CHECK` |

- 个数用 `_count`、容量用 `capacity`、数组位置用 `_index`、标识用 `_id`，不要混用。
- 时间和大小注明单位，如 `timeout_ms`、`elapsed_ns`、`size_bytes`。
- bool 用 `is_`、`has_`、`closed_` 或能直接读懂的状态；避免含糊的 `flag1`、`state2`。
- `i` / `j` 可用于短循环；算法业务参数不使用 `p1`、`tmp2`。
- `try_` 表示不会为了等待条件而阻塞，但 CAS 重试与正式进度保证仍须单独解释；D12 的失败语义以其题面为准。
- 不在学员头文件写 `using namespace std;`；测试套件的简化不作为实现风格示范。

## 注释与接口

新 `.hpp/.cpp` 有 `@file` / `@brief`。公共方法说明参数、返回哨兵值、可能异常、调用线程和生命周期要求。与声明分开定义时，把完整文档放在声明处。

共享字段注释回答“谁能写、谁能读、何时安全复用”，原子操作说明同步目的，避免逐行翻译代码。在关键发布、退休、退出处标出线性化/回收依据。

## 行为要求

- 默认 RAII；读保护或持锁区中抛异常也不能遗留锁/活跃标记。
- 公开接口复制共享值，不能让保护期内的裸引用逃逸；callback 生命周期明确。
- 不能因为没有 mutex 就声称 lock-free；不能用 volatile 修补数据竞争。
- 析构前先停止新工作，唤醒等待者，排空/取消按契约处理，join 后再释放。
- 先正确再缩小 memory_order；每次变更附 happens-before 推理和反例测试。
- 本地测试是学习工具，不通过识别 seed、测试名、LAB_ID 或修改评分脚本伪造结果。

命名、算法选择和证明不能靠简单正则可靠评分，所以不冒充自动验收项。

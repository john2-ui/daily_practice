# 设计与复盘

## 契约与所有权
TODO: 并发模型、每个共享字段的读写者、构造/析构前置条件。

## 不变量
TODO: 至少三个可检验的不变量。

## 线性化点与进度保证
TODO: 每个操作成功/失败的生效点；不适用时解释理由。

## 内存序与生命周期
TODO: 原子操作 / 内存序 / 同步对象 / happens-before 理由；谁负责回收。

## 测试证据
TODO: 命令、种子、结果路径、Sanitizer 未验证项与局限。

## 优化实验
TODO: 基线、单一变更、输入、机器、重复次数、原始结果；无优化也写明理由。

## 今日复盘
TODO: 用时、卡点、最高提示级别、AI 使用方式、下次闭卷重写日期。

## 今日错误记录（D14）

1. **只按偏移量对齐，没有按真实地址对齐**
   - 原写法：`aligned_cursor = (cursor_ + alignment - 1) & ~(alignment - 1)`。
   - 问题：这只保证相对 `data_.get()` 的偏移是 `alignment` 的倍数，但 `std::make_unique<std::byte[]>` 的基址只保证 `std::byte` / `operator new[]` 的对齐，常见情况下不保证 64 字节对齐。
   - 反例：当 `alignment = 64`、基址 `% 64 = 16` 时，返回地址 `% 64` 仍为 16，`release/model` 在 `tests/suites/arena.hpp:43` 断言失败。
   - 注意：ASAN/TSAN 下 `model` 通过只是因为对应分配器恰好给了更大对齐，不能说明实现正确。

2. **第一次修复 padding 时只按基址算，忘记加上当前游标**
   - 错误点：用 `base & (alignment - 1)` 计算 padding，只对第一次 `cursor_ == 0` 的分配有效。
   - 反例：第一次分配后 `cursor_ != 0`，下一次 `alignment = 64` 时返回地址 `% 64` 仍可能不为 0（复现：`i=1, bytes=6, alignment=64` 时余数为 48）。
   - 正确做法：先算当前真实地址 `base + cursor_`：
     ```cpp
     const std::uintptr_t current = base + cursor_;
     const std::size_t misalignment = current & (alignment - 1);
     const std::size_t padding = (alignment - misalignment) & (alignment - 1);
     ```

3. **容量检查存在无符号加法溢出隐患**
   - 原写法：`if (aligned_cursor + bytes > capacity_)`。
   - 问题：当 `aligned_cursor > 0` 且 `bytes` 接近 `SIZE_MAX` 时，加法会回绕成小值，错误通过检查并修改游标。
   - 修正：先检查 `padding > capacity_ - cursor_`，再检查 `bytes > capacity_ - aligned_cursor`，用减法避免溢出。

4. **验证流程上的教训**
   - 不能因为 `basic` / ASAN / TSAN 通过就判断修完；本题的 release 分配器对齐与 sanitizer 分配器不同，必须运行完整的 `make grade DAY=14`。
   - 修复对齐问题时要用真实地址和具体反例验证，而不是只改公式后看部分用例。

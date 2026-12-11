# 设计与复盘

## 契约与所有权
1. 这个邮箱只有一个写线程，还有一个读线程
2. 传递通道只能被写线程写一次信息
3. 读线程可以尝试读取多次邮箱，在写线程发布完成之前，读线程应该返回nullopt
4. 所以要有一个变量用来标记写线程有没有写，还要一个Payload副本来返回给读线程

## 不变量
提前说明：变量A：标记邮箱是否已被写，变量B：Payload副本；线程甲：写线程，线程乙：读线程
1. 开始时A为false，B为空（nullptr)
2. 甲写之前，状态和开始时一致
3. 甲写完成后，更改A为true，B为甲的Payload完整副本
4. 乙在上述过程中任何时间try_read，都先检查A是否为true，为true返回B

## 线性化点与进度保证
沿用不变量中的说明：
1. 成功点在与变量A的值，对于甲，写之前A必须是false的，对于乙，读到值的前提是A为true
2. 甲失败只有A为true的时候，乙读不到值返回nullopt只有A为false的情况

## 内存序与生命周期
TODO: 原子操作 / 内存序 / 同步对象 / happens-before 理由；谁负责回收。

## 测试证据
- `make test DAY=01`：默认种子 `20260915`，release 的 basic、edge、model、stress 均通过，行为与格式 100/100。报告：`reports/d01-20261211T081046.190723Z-grade.json`。
- `make grade DAY=01`：同一种子，release、ASan/UBSan、TSan 的 basic、edge、model、stress 均通过；完整自动验收 PASS。报告：`reports/d01-20261211T081050.789364Z-grade.json`。
- 以上 Sanitizer 模式已运行并通过；测试和压力测试不能证明线性化或穷尽所有线程交错，人工验收仍待完成。

## 优化实验
TODO: 基线、单一变更、输入、机器、重复次数、原始结果；无优化也写明理由。

## 今日复盘
TODO: 用时、卡点、最高提示级别、AI 使用方式、下次闭卷重写日期。
- 本题不支持重复发布；同一个 Mailbox 只能调用一次 publish，不需要处理第二次调用。

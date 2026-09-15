# 分层提示（可选）

## Level 1

先写一张读者宣布、指针读取、发布、推进与扫描的时序表。

## Level 2

INACTIVE 与合法 epoch 必须不同；相等 epoch 不能回收。

## Level 3

教学版元数据全部 seq_cst，进入后复查全局 epoch；不能只改几个 memory_order 就声称优化完成。

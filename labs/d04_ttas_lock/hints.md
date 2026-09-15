# 分层提示（可选）

## Level 1

先实现互斥语义，再减少失败 RMW。

## Level 2

轮询失败时只读原子状态，获取时才交换。

## Level 3

成功获取 acquire，释放 release；不要使用 volatile 代替原子。

# 分层提示（可选）

## Level 1

区分实际地址对齐与仅对齐偏移。

## Level 2

先计算 padding，再用减法检查剩余空间，防止加法溢出。

## Level 3

失败时不提交新游标；reset 不会自动析构 placement-new 的对象。

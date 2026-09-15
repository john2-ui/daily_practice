# 分层提示（可选）

## Level 1

把 accepting、队列为空和 worker 退出的条件写清楚。

## Level 2

任务在队列锁外执行。

## Level 3

packaged_task 保存异常；关闭后继续消费队列，直到关闭且空。

# 分层提示（可选）

## Level 1

等待的是谓词，不是通知本身。

## Level 2

检查 held 与进入 wait 必须受同一内部锁保护。

## Level 3

wait 使用谓词版本；unlock 改状态后通知。

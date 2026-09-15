# 分层提示（可选）

## Level 1

先定义关闭后缓存中已有消息的处理。

## Level 2

not_empty 与 not_full 都把 closed 纳入等待谓词。

## Level 3

close 在锁内更新状态，再通知两类等待者；不要在持锁状态忙等。

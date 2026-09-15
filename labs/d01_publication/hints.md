# 分层提示（可选）

## Level 1

先画出普通 payload 与 ready 标志的访问顺序。

## Level 2

读者只能在观察到发布标志之后接触 payload。

## Level 3

为 ready 的发布与读取配对 release/acquire；不要把 payload 再次写入。

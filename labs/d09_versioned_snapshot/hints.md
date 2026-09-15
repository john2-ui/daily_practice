# 分层提示（可选）

## Level 1

重读版本无法撤销已发生的 C++ 数据竞争。

## Level 2

payload 的每个并发访问字段也必须是 atomic。

## Level 3

先用全 seq_cst 证明：两次读到同一偶数版本之间没有写者修改。

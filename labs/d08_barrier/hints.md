# 分层提示（可选）

## Level 1

只用到达计数会混淆相邻两轮。

## Level 2

每个等待者保存自己进入时的 generation。

## Level 3

最后一个线程清零到达数、推进 generation、notify_all；其他线程等待代次变化。

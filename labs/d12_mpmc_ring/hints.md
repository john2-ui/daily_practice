# 分层提示（可选）

## Level 1

先在纸上追踪容量边界、槽索引和逻辑位置。

## Level 2

SPSC 由两端各自维护位置；MPMC 还需要每个 cell 的代次。

## Level 3

发布 payload 与通知槽可读使用 release/acquire；消费后复用槽也要建立反向同步。

# 设备直连路径

[English](PEER.md) · [tauWAVE](README.zh-CN.md) · [C++ 接口](include/tau/wave/peer_path.hpp)

包含头文件 `<tau/wave/peer_path.hpp>`，使用 `tau::wave` 命名空间。构建 `tau_wave_peer` 需要上层工程提供 `tau_transfer_core` 和启用 P2P 支持的 PACE。

## 收集本端信息

在绑定具体地址的套接字上调用 `peer_offer::gather`。使用可信 STUN 服务器的数字 IP 地址，也可以指定 IPv4 TURN 服务器。经认证的信令通道只发送 `offer.local`。

协商完成前保留整个 offer。若中途放弃，请主动释放 TURN 分配。收集、连通性检查和业务流量共用同一个直连套接字。

## 建立路径

在 `peer_grant` 中提供对端描述、独立授权的端点列表、ICE 角色和有限的建连期限。端点使用规范的数字 IP 地址和精确端口，两端的 ICE 角色相反。

在活动的任务组内调用 `peer_path<Peer>::open`。该任务组持有 ICE 读取任务。连通性检查超时且仍处于授权与上层任务的期限内时，才会调用可选的中继工厂。中继需单独授权。返回的会话在两条路径上都会核对逻辑对端。

## 统计流量与释放路径

通过 `route()` 区分流量路径。用 `shutdown()` 正常释放 TURN 分配。网络变化后，两端先重新交换 offer 与授权，再调用 `restart`。应用层中继需单独重新建立。

## 核对对端

ICE 检查只能确认可达性。应用数据报需要使用具备身份认证能力的协议，例如 QUIC。过期的授权会阻止新路径建立。撤销授权时，信令管理方还需关闭活动路径。

适配器每次提名和重启都会执行 [PACE 1.3.3 引入的端点策略](https://github.com/TabNahida/PACE/issues/71)。ICE 检查和响应必须匹配 IP 地址及端口，包括对端反射候选和 TURN 路径。适配器也会核对原始 offer 与最终候选对。

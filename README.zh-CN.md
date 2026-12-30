# tauWAVE

[English](README.md) · 简体中文　|　[动手教程](docs/tutorial/README.zh-CN.md) · [设备直连](PEER.zh-CN.md) · [版本说明](RELEASE_NOTES.md)

**Wide-area Access and Virtualization Engine** · tauWAVE 提供代理接入、VPN 端点和按账号隔离的虚拟网络。同一个 `tauwave` 可执行文件读取不同的 TOML 配置，分别承担客户端或服务端角色。

> [0.1.0 Alpha 3](RELEASE_NOTES.md) 是测试预览版。IKEv2 仍处于实验阶段。升级前请备份配置、设备记录、租约和用量数据。

## 试用本机订单看板

用一个本机订单看板比较直连、SOCKS5 和 HTTP CONNECT。想知道代理地址和目标地址分别该填什么？先读[两个开发工具，共用一个本机代理](docs/tutorial/README.zh-CN.md)。

在 Linux 或 macOS 上准备好 Python 3.9+、curl 和 `PATH` 中的 `tauwave`，从仓库根目录运行。需要编译程序时，见[源码构建](docs/BUILD.zh-CN.md)。

```sh
python3 -I -B examples/loopback.py
```

示例在回环地址启动临时看板和 WAVE，验证三次响应后自动退出。只想手动启动代理时，运行 `tauwave run -c examples/client.toml`。该入口没有认证，请保持回环监听。

## 运行时

![本机请求经混合入口和路由到达 HTTP 服务。服务端配置按认证后的账号、设备和目标选择出站。](docs/diagrams/access.svg)

| 目标 | 从这里开始 |
|---|---|
| 只向指定设备开放本机服务 | [阅读服务端策略](docs/tutorial/README.zh-CN.md#如果只允许访问看板怎么办) · [配置示例](examples/server.toml) |
| 分配稳定的 IPv4 和 IPv6 地址 | [地址池](include/tau/wave/vnet/addressing.hpp) · [VNet 交换表](include/tau/wave/vnet/switch.hpp) |
| 让已授权的设备建立连接 | [设备直连](PEER.zh-CN.md) · [C++ 适配器](include/tau/wave/peer_path.hpp) |
| 管理设备注册与订阅 | `tauwave enroll` · [注册指南](https://github.com/tauCloud/tauEDGE/blob/main/docs/ENROLLMENT.md) |
| 配置 VPN 与设备组网 | [WireGuard](https://github.com/tauCloud/tauEDGE/blob/main/docs/WIREGUARD.md) · [IKEv2/IPsec](https://github.com/tauCloud/tauEDGE/blob/main/docs/IPSEC.md) · [VNet](https://github.com/tauCloud/tauEDGE/blob/main/docs/NETWORKS.md) |
| 配置配额与统计用量 | [账号策略与上报](https://github.com/tauCloud/tauEDGE/blob/main/docs/CONTROL.md) · [本机管理](https://github.com/tauCloud/tauEDGE/blob/main/docs/MANAGEMENT.md) |

[运行时](runtime/edge/)保留早期 EDGE 部署的 C++ 命名空间、接入配置字段和命令行约定。迁移时把网站监听、缓存和公网转发交给独立的 [tauEDGE](https://github.com/tauCloud/tauEDGE) 进程。WAVE 管理会话、配额、用量计数、账期快照及上报。定价、发票和收款由外部计费系统处理。

**库开发者** · `tau_wave_vnet` 使用 FIN 解析数据包。`assign_addresses` 会保留仍符合条件的历史分配。`switch_table` 在发送方的账号范围内检查设备和子网权限，不同账号可以使用重叠地址。可选的 `tau_wave_peer` 适配器使用 PACE 和 [tauTIDE](https://github.com/tauCloud/tauTIDE) 的数据报接口。

运行 `tauwave --help` 查看设备注册、VNet 命令、凭据生成和离线账本操作。为每个进程分别准备配置文件和状态目录。

## 与 HTTP/3 网站共用 UDP 端口

WAVE 可以同时处理 Hysteria 2 和 HTTP/3 的 QUIC 与 TLS 连接。EDGE 用专用的回环 HTTP 监听器提供公开网站。只有一个进程绑定公网 UDP 地址，EDGE 还可用相同端口号在 TCP 上提供 HTTPS。

[双进程配置指南](docs/http3.zh-CN.md)说明监听设置、保留路径 `POST /auth`、请求头过滤和重载行为。

## 构建与测试

[源码教程](docs/BUILD.zh-CN.md)使用 Xmake 3、C++23 和 PACE 1.4.1 配方。配置好 FIN 与 TIDE 后，在相同终端运行完整测试。

```sh
xmake build -a -y
xmake test
```

默认构建输出 `tauwave wave tide tun`。要内置原生隧道与 frp，请在配置命令中增加 `--tunnels=enabled --port_dir=../tauPORT`，功能列表会增加 `port`。客户端和服务端构建都包含 FIN，客户端只有显式配置后才打开 TUN 设备。WireGuard 可使用 FIN 的用户态协议栈在服务端出网。

## 许可

适用 [AGPL-3.0-only](LICENSE) 或[单独商业许可](LICENSING.md)。最初的代码拆分自 [tauEDGE 的 bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6)。早期发布的内容保留原有许可条款。

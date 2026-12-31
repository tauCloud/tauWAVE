# tauWAVE

[English](README.md) · 简体中文 · [版本说明](RELEASE_NOTES.md)

代理接入、VPN 和设备组网，由同一个 `tauwave` 程序提供，按账号和设备管理权限。

![用户设备通过 SOCKS、HTTP、AnyTLS、VLESS、Hysteria 2、WireGuard 或 IKEv2 接入。tauWAVE 识别账号和设备，按配额和路由规则决定直连、转给下一级代理、进入设备组网或拒绝。](docs/diagrams/access.zh-CN.svg)

客户端和服务端是同一个程序，区别只在配置文件。

## 快速开始

需要 `PATH` 中有 `tauwave`，没有的话先[从源码构建](docs/BUILD.zh-CN.md)。在仓库根目录启动一个本机代理：

```sh
tauwave run -c examples/client.toml
```

另开一个终端，通过它访问网页：

```sh
curl -x socks5h://127.0.0.1:1080 https://example.com/
```

这个入口没有密码，只能留在本机使用。接下来看[限制谁能访问什么](docs/tutorial/README.zh-CN.md)。

## 文档

| 要做的事 | 文档 | 示例配置 |
|---|---|---|
| 运行代理，限制设备能访问的地址 | [本机代理与访问规则](docs/tutorial/README.zh-CN.md) | [客户端](examples/client.toml) · [服务端](examples/server.toml) |
| 部署 AnyTLS、VLESS 或 Hysteria 2 | 示例内有说明 | [AnyTLS](examples/server-anytls.toml) · [VLESS REALITY](examples/server-vless-reality.toml) · [Hysteria 2](examples/server-hysteria2.toml) |
| 连接上面的服务端，或接管整机流量 | 示例内有说明 | [AnyTLS](examples/client-anytls.toml) · [VLESS](examples/client-vless.toml) · [Hysteria 2](examples/client-hysteria2.toml) · [TUN](examples/client-tun.toml) |
| 按账号选择内网，或让设备互相访问 | [账号路由与设备组网](docs/NETWORKS.zh-CN.md) | [账号路由](examples/account-routing.toml) · [VPN 上游](examples/vpn-upstreams.toml) |
| 用系统自带或标准客户端接入 VPN | [WireGuard](docs/WIREGUARD.zh-CN.md) · [IKEv2/IPsec](docs/IPSEC.zh-CN.md)（实验性） | [IKEv2](examples/ikev2.toml) |
| 用链接给用户发放设备配置 | [设备注册与订阅](docs/ENROLLMENT.zh-CN.md) | [enrollment](examples/enrollment/) |
| 两端都在 NAT 后面 | [Hysteria 2 Realms](docs/REALMS.zh-CN.md) · [设备直连接口](PEER.zh-CN.md) | |
| 网站和代理共用端口 | [共用 UDP 端口](docs/http3.zh-CN.md) · [完整步骤](https://github.com/tauCloud/tauEDGE/blob/main/docs/tutorial/shared-port.zh-CN.md) | [site-wave](examples/site-wave.toml) |
| 设置配额、上报用量、本机管理 | [账号同步](https://github.com/tauCloud/tauEDGE/blob/main/docs/CONTROL.md) · [管理接口](https://github.com/tauCloud/tauEDGE/blob/main/docs/MANAGEMENT.md) | [proxy-access](examples/proxy-access.toml) |

示例里的密码、密钥和证书都是公开的，部署前必须更换。

当前是 [0.1.0 Alpha 3](RELEASE_NOTES.md) 测试预览版，升级前请备份配置、设备记录、租约和用量数据。

## 和其他项目的关系

网站和公网转发由 [tauEDGE](https://github.com/tauCloud/tauEDGE) 负责，它可以站在 tauWAVE 前面分流。代理和 VPN 协议来自 [tauTIDE](https://github.com/tauCloud/tauTIDE)，IP 协议栈来自 [tauFIN](https://github.com/tauCloud/tauFIN)。构建时加上 `--tunnels=enabled --port_dir=../tauPORT`，可以把 [tauPORT](https://github.com/tauCloud/tauPORT) 的隧道一起编译进来。

作为 C++ 库使用时，从[地址池](include/tau/wave/vnet/addressing.hpp)、[交换表](include/tau/wave/vnet/switch.hpp)和[直连路径](include/tau/wave/peer_path.hpp)开始。

## 许可

[AGPL-3.0-only](LICENSE) 或[商业许可](LICENSING.md)。代码最初拆分自 [tauEDGE bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6)，更早发布的内容沿用原有条款。

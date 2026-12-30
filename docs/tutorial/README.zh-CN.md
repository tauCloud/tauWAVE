# 两个开发工具，共用一个本机代理

[English](README.md) · [源码构建](../BUILD.zh-CN.md) · [项目首页](../../README.zh-CN.md)

你在本机 `127.0.0.1:8080` 跑了一个订单看板。调试工具只支持 SOCKS5，测试工具却要求填写 HTTP 代理。怎么让两个工具**共用一个代理地址**，同时保持看板和系统代理设置不变？

两个工具的代理地址都填 `127.0.0.1:1080`，访问的页面仍是 `http://127.0.0.1:8080/orders`。先分清这两个端口各自做什么。

![比较客户端混合入口与按账号和设备授权的服务端入口。](../diagrams/access.svg)

## 一个入口为什么能接两种请求

先看图的上半部分。打开 [client.toml](../../examples/client.toml)，决定请求走向的是下面两段。

```toml
[[inbound]]
tag = "local"
type = "mixed"
listen = "127.0.0.1:1080"

[[outbound]]
tag = "direct"
type = "direct"
```

**第一段连接，从工具到 WAVE。** `listen` 指定 WAVE 接受连接的地址。`mixed` 让同一个入口识别 SOCKS5 和 HTTP CONNECT。两个工具使用不同的握手方式，但都在告诉 WAVE 同一件事，请帮我连接 `127.0.0.1:8080`。

**第二段连接，从 WAVE 到看板。** 此配置只有一个出站 `direct`，WAVE 会直接向工具指定的目标建立第二条 TCP 连接。通路建立后，工具发出 `GET /orders`，页面沿这两条连接原路返回。

这也解释了为什么配置中找不到 `8080`。目标由使用代理的工具提供，换一个工具就可能请求别的服务。这份示例没有认证，请保留回环监听。

## 用一个终端验证

在 Linux 或 macOS 上进入仓库根目录，准备 Python 3.9 或更新版本、curl 和 `PATH` 中的 `tauwave`。请先腾出 TCP 端口 1080 和 8080。自己编译的程序可按[构建说明](../BUILD.zh-CN.md)指定路径。

```sh
python3 -I -B examples/loopback.py
```

[演示程序](../../examples/loopback.py)会临时启动看板，用 curl 模拟两个工具，最后关闭看板和 WAVE。在日志中找到下面三行。

```text
direct         orders: 3
SOCKS5         orders: 3
HTTP CONNECT   orders: 3
```

第一条请求在 **WAVE 启动之前**就完成了，说明看板本身可以访问。后两条都经过 1080，用不同的协议读到了同一份订单数据。如果只有第一条成功，先看 WAVE 的启动日志，再检查入口类型是否仍为 `mixed`。

**动手改一个字段。** 在干净的 [client.toml](../../examples/client.toml) 中把 `type = "mixed"` 改成 `type = "socks"`，再运行一次。直连和 SOCKS5 两行仍会出现，HTTP CONNECT 会在入口失败。把类型改回 `mixed`，确认三行都恢复正常。

## 如果只允许访问看板怎么办

上半张图解决了协议兼容问题。下半张图要解决的是访问范围。假设团队的笔记本可以通过代理访问 8080 上的订单看板，但不能借此访问 8081 上的管理后台。

这种需求可参考 [server.toml](../../examples/server.toml)。两份示例都绑定 1080，请分开运行。服务端使用 SOCKS 入口，用户配置把认证成功的会话关联到账号 `team` 和设备 `laptop`。下面的路由规则会用到这两个身份。

```toml
[route]
final = "deny"

[[route.rules]]
inbound = ["office-proxy"]
network = ["tcp"]
account_id = ["team"]
device_id = ["laptop"]
ip_cidr = ["127.0.0.1/32"]
port = [8080]
outbound = "local-service"
```

沿着这个设备发出的两次请求读规则。`local-service` 与 `deny` 都是文件上方定义的出站名称。

| TCP 目标 | 规则如何处理 |
|---|---|
| `127.0.0.1:8080` | 条件全部满足，`local-service` 直接连接看板。 |
| `127.0.0.1:8081` | 端口不匹配，又没有其他匹配规则，`final` 选择 `deny` 出站，拒绝连接。 |

这里的 `127.0.0.1` 指运行 WAVE 的机器。把代理迁到另一台主机时，需要重新核对目标地址。这条规则只约束经过代理的连接，看板本身的访问权限仍要单独管理。

示例密码已公开，部署前请更换。不要通过不可信网络明文发送 SOCKS 凭据。若要让代理与网站共用端口，继续阅读[与 EDGE 共享 HTTP/3](../http3.zh-CN.md)。

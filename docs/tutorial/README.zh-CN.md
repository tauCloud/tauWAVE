# 本机代理与访问规则

[English](README.md) · [tauWAVE](../../README.zh-CN.md) · [从源码构建](../BUILD.zh-CN.md)

先在本机跑一个代理，再加上账号和规则，让某台设备只能访问指定的服务。

## 一个端口同时支持 SOCKS5 和 HTTP

[client.toml](../../examples/client.toml) 是最小的配置，一个入口，一个出口：

```toml
[[inbound]]
tag = "local"
type = "mixed"
listen = "127.0.0.1:1080"

[[outbound]]
tag = "direct"
type = "direct"
```

`mixed` 会自动识别 SOCKS5 和 HTTP CONNECT，两种工具都可以把代理地址填成 `127.0.0.1:1080`。要访问的地址由工具提供，所以配置里不用写。

仓库里的脚本会启动一个临时网页和 tauWAVE，分别用直连、SOCKS5 和 HTTP 代理访问，然后自动退出。需要 Python 3.9+、curl，并空出 1080 和 8080 端口。

```sh
python3 -I -B examples/loopback.py
```

日志里应有这三行：

```text
direct         orders: 3
SOCKS5         orders: 3
HTTP CONNECT   orders: 3
```

只有第一行时，说明网页正常而代理有问题，先看 tauWAVE 的启动日志。只缺最后一行时，检查入口是不是写成了 `type = "socks"`，它不支持 HTTP CONNECT。

如果程序不在 `PATH` 里，加上 `--wave /path/to/tauwave`。

## 只允许设备访问一个服务

没有认证的入口只能自己用。给别人用时，要知道是谁，还要限制能去哪里。[server.toml](../../examples/server.toml) 里的用户登录后会对应到账号 `team` 和设备 `laptop`，再由路由规则决定去向：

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

一条规则里的条件要全部满足才算匹配，都不匹配时走 `final`。所以这台设备访问 `127.0.0.1:8080` 会放行，访问 `127.0.0.1:8081` 会被拒绝。

规则里的 `127.0.0.1` 是运行 tauWAVE 的那台机器，不是用户的设备。规则也只管经过代理的连接，服务本身的权限还要另外设置。

两份示例都监听 1080，不要同时运行。

## 部署之前

- 更换示例密码。
- SOCKS 的密码是明文传输的，不要直接暴露到公网。远程使用请换成 [AnyTLS](../../examples/server-anytls.toml)、[VLESS](../../examples/server-vless-reality.toml) 或 [Hysteria 2](../../examples/server-hysteria2.toml)。
- 需要访问内网或让设备互通时，看[账号路由与设备组网](../NETWORKS.zh-CN.md)。

# Local proxy and access rules

[简体中文](README.zh-CN.md) · [tauWAVE](../../README.md) · [Build from source](../BUILD.md)

Run a proxy on your own machine first, then add an account and a rule so that one device can reach one service and nothing else.

## SOCKS5 and HTTP on one port

[client.toml](../../examples/client.toml) is about as small as a configuration gets, with one listener and one outbound:

```toml
[[inbound]]
tag = "local"
type = "mixed"
listen = "127.0.0.1:1080"

[[outbound]]
tag = "direct"
type = "direct"
```

`mixed` recognizes both SOCKS5 and HTTP CONNECT, so either kind of tool can use `127.0.0.1:1080` as its proxy address. The tool supplies the destination, which is why it does not appear in the file.

A script in the repository starts a temporary page and tauWAVE, fetches the page directly, over SOCKS5 and over the HTTP proxy, and then exits. It needs Python 3.9+, curl and free ports 1080 and 8080.

```sh
python3 -I -B examples/loopback.py
```

Look for these three lines in the log:

```text
direct         orders: 3
SOCKS5         orders: 3
HTTP CONNECT   orders: 3
```

If you only see the first one, the page works and the proxy does not, so check the startup log of tauWAVE. If only the last one is missing, check whether the listener says `type = "socks"`, which does not support HTTP CONNECT.

If the program is not on your `PATH`, add `--wave /path/to/tauwave`.

## Let a device reach only one service

A listener without a login is only for yourself. Once others use it, you need to know who they are and limit where they can go. In [server.toml](../../examples/server.toml), a user who logs in is mapped to the account `team` and the device `laptop`, and route rules decide the rest:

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

A rule matches only when all of its conditions do. If no rule matches, `final` applies. This device can therefore connect to `127.0.0.1:8080`, while `127.0.0.1:8081` is refused.

In a rule, `127.0.0.1` is the machine running tauWAVE, not the user's device. Rules only cover connections that go through the proxy, so the service still needs its own access control.

Both examples listen on 1080. Do not run them at the same time.

## Before you deploy

- Replace the sample password.
- SOCKS sends passwords in the clear, so do not expose it to the internet. For remote use, switch to [AnyTLS](../../examples/server-anytls.toml), [VLESS](../../examples/server-vless-reality.toml) or [Hysteria 2](../../examples/server-hysteria2.toml).
- To reach private networks or connect devices to each other, see [Accounts and networks](../NETWORKS.zh-CN.md) (Chinese).

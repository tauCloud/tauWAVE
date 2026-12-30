# Two development tools, one local proxy

[简体中文](README.zh-CN.md) · [Build from source](../BUILD.md) · [Project home](../../README.md)

Your order dashboard runs on `127.0.0.1:8080`. One development tool speaks SOCKS5. The other needs an HTTP proxy. You want to give both tools the **same proxy address** without touching the dashboard or changing the system proxy.

Use `127.0.0.1:1080` as the proxy address in both tools. Keep `http://127.0.0.1:8080/orders` as the URL you request. Those two port numbers have different jobs.

![Compare the mixed client listener with a server listener that requires a matching account and device.](../diagrams/access.svg)

## Why the same port works

Follow the top row of the diagram. These are the two parts of [client.toml](../../examples/client.toml) that determine the request path.

```toml
[[inbound]]
tag = "local"
type = "mixed"
listen = "127.0.0.1:1080"

[[outbound]]
tag = "direct"
type = "direct"
```

**The tool connects to WAVE.** `listen` tells WAVE where to accept connections. `mixed` lets it understand both SOCKS5 and HTTP CONNECT. The tool’s proxy setting selects the handshake. In either case the tool asks WAVE to open a connection to `127.0.0.1:8080`.

**WAVE connects to the dashboard.** The only outbound is `direct`. WAVE opens a second TCP connection to the requested destination. The tool sends `GET /orders` over the established path. The page travels back along both connections.

This explains why `8080` appears nowhere in the file. The application supplies the destination. A different application could request another service. Keep this unauthenticated example on loopback.

## See it in one terminal

On Linux or macOS, start at the repository root with Python 3.9+, curl and `tauwave` on your `PATH`. Leave TCP ports 1080 and 8080 free. If you built WAVE locally, use the [build guide](../BUILD.md) to pass the executable path.

```sh
python3 -I -B examples/loopback.py
```

The [demo](../../examples/loopback.py) starts a temporary dashboard, uses curl in place of the two tools and shuts down both processes. Find these three lines among the logs.

```text
direct         orders: 3
SOCKS5         orders: 3
HTTP CONNECT   orders: 3
```

The first request finishes **before WAVE starts**. It proves the dashboard works on its own. The next two take different paths through port 1080 to the same page. If only the first succeeds, check the WAVE startup message and make sure the inbound still uses `mixed`.

**Try one change.** In a clean copy of [client.toml](../../examples/client.toml), change only `type = "mixed"` to `type = "socks"` and repeat the command. The direct and SOCKS5 lines should still appear. HTTP CONNECT should fail at the listener. Restore `mixed` and verify all three lines again.

## What if only the dashboard should be reachable?

The top row solved a protocol problem. The bottom row solves a permission problem. Suppose a laptop should reach the dashboard on 8080 but should never use the proxy to reach the local admin service on 8081.

Switch to [server.toml](../../examples/server.toml) for this case. The two examples bind the same port, so run them separately. The server uses a SOCKS listener. Its user entry assigns the authenticated session to account `team` and device `laptop`. The following rule uses those identities.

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

Trace two requests from that device. `local-service` and `deny` are the tags of the two outbounds defined earlier in the file.

| TCP destination | Decision |
|---|---|
| `127.0.0.1:8080` | Every condition matches. `local-service` opens a direct connection to the dashboard. |
| `127.0.0.1:8081` | The port differs. No other rule matches, so `final` selects `deny`, the blocking outbound. |

Here `127.0.0.1` refers to the machine running WAVE. If you move the proxy to another host, revisit the destination rule. The rule limits connections through this proxy only. The dashboard still needs its own access policy.

The sample password is public. Replace it before deployment and keep plaintext SOCKS credentials off untrusted networks. For a different use case, see [how to share HTTP/3 with EDGE](../http3.md).

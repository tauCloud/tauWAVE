# tauWAVE

English · [简体中文](README.zh-CN.md)　|　[Hands-on tutorial](docs/tutorial/README.md) · [Peer paths](PEER.md) · [Release notes](RELEASE_NOTES.md)

**Wide-area Access and Virtualization Engine** · Run `tauwave` as a client or server for proxy access, VPN endpoints and account-scoped virtual networks. A single executable loads different TOML files for each role.

> [0.1.0 Alpha 3](RELEASE_NOTES.md) is a testing preview. IKEv2 remains experimental. Back up configuration, device records, leases and usage data before upgrading.

## Try the local dashboard

Compare direct access, SOCKS5 and HTTP CONNECT against one local dashboard. [The tutorial](docs/tutorial/README.md) shows which address belongs in the proxy setting and which belongs in the URL.

On Linux or macOS, use Python 3.9+, curl and `tauwave` on your `PATH`. Run this command at the repository root. Need an executable? See [Build from source](docs/BUILD.md).

```sh
python3 -I -B examples/loopback.py
```

The example starts a temporary page and WAVE on loopback, checks three responses and exits. To run just the proxy, use `tauwave run -c examples/client.toml`. Keep this unauthenticated listener on loopback.

## Runtime

![A proxy request enters the mixed listener, passes routing and reaches a local HTTP service. In the server profile, authenticated account and device rules select the allowed destination.](docs/diagrams/access.svg)

| What you need | Where to start |
|---|---|
| Restrict a local service to one device | [Read the server policy](docs/tutorial/README.md#what-if-only-the-dashboard-should-be-reachable) · [Example](examples/server.toml) |
| Assign stable IPv4 and IPv6 addresses | [Address pools](include/tau/wave/vnet/addressing.hpp) · [VNet switch](include/tau/wave/vnet/switch.hpp) |
| Connect authorized peers | [Peer paths](PEER.md) · [C++ adapter](include/tau/wave/peer_path.hpp) |
| Manage device enrollment and subscriptions | `tauwave enroll` · [Enrollment guide](https://github.com/tauCloud/tauEDGE/blob/main/docs/ENROLLMENT.md) |
| Configure VPNs and device networks | [WireGuard](https://github.com/tauCloud/tauEDGE/blob/main/docs/WIREGUARD.md) · [IKEv2/IPsec](https://github.com/tauCloud/tauEDGE/blob/main/docs/IPSEC.md) · [VNet](https://github.com/tauCloud/tauEDGE/blob/main/docs/NETWORKS.md) |
| Apply quotas or record usage | [Account policy and reporting](https://github.com/tauCloud/tauEDGE/blob/main/docs/CONTROL.md) · [Local management](https://github.com/tauCloud/tauEDGE/blob/main/docs/MANAGEMENT.md) |

The [runtime](runtime/edge/) retains the C++ namespace, access configuration fields and CLI conventions of earlier EDGE deployments. Move site listeners, caches and public forwarding into a separate [tauEDGE](https://github.com/tauCloud/tauEDGE) process. WAVE tracks sessions, quotas, usage counters and reporting periods. Pricing, invoices and payments belong to the external billing system.

**For library users** · `tau_wave_vnet` uses FIN packet parsing. `assign_addresses` preserves eligible prior assignments. `switch_table` checks device and subnet permissions within the sender’s account, so addresses can overlap across accounts. The optional `tau_wave_peer` adapter uses PACE and [tauTIDE](https://github.com/tauCloud/tauTIDE) datagrams.

Run `tauwave --help` for device registration, VNet commands, credential generation and offline ledger operations. Use a separate configuration and state directory for each process.

## Share one UDP port with an HTTP/3 site

WAVE can terminate QUIC and TLS for Hysteria 2 and HTTP/3. EDGE serves public website requests on a dedicated HTTP loopback listener. Only one process binds the public UDP address. EDGE may also serve HTTPS on TCP with that port number.

Follow the [two-process configuration](docs/http3.md) for listener settings, the reserved `POST /auth` path, header filtering and reload behavior.

## Build and test

The [source tutorial](docs/BUILD.md) uses Xmake 3, C++23 and the PACE 1.4.1 recipe. With FIN and TIDE configured, run the full test suite from the same shell.

```sh
xmake build -a -y
xmake test
```

The default build prints `tauwave wave tide tun`. To embed native and frp tunnels, add `--tunnels=enabled --port_dir=../tauPORT` to the configuration command. This adds `port` to the feature list. FIN ships in client and server builds. Opening a client TUN device requires explicit configuration. WireGuard can use FIN’s userspace stack for server-side egress.

## Licensing

[AGPL-3.0-only](LICENSE) or a [separate commercial license](LICENSING.md). The initial extraction came from [tauEDGE at bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6). Earlier publications retain their original terms.

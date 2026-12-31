# tauWAVE

English · [简体中文](README.zh-CN.md) · [Release notes](RELEASE_NOTES.md)

Proxy access, VPN and device networks in one program, `tauwave`, with permissions per account and device.

![Devices connect over SOCKS, HTTP, AnyTLS, VLESS, Hysteria 2, WireGuard or IKEv2. tauWAVE identifies the account and device, then quotas and route rules choose a direct connection, another proxy, the device network or a block.](docs/diagrams/access.svg)

Client and server are the same program. Only the configuration file differs.

## Quick start

You need `tauwave` on your `PATH`. If you do not have it, [build it from source](docs/BUILD.md). Start a local proxy from the repository root:

```sh
tauwave run -c examples/client.toml
```

Use it from another terminal:

```sh
curl -x socks5h://127.0.0.1:1080 https://example.com/
```

This listener has no password, so keep it on your own machine. Next, [limit who can reach what](docs/tutorial/README.md).

## Documentation

Pages marked (zh) are only available in Chinese for now. The example files have English comments.

| You want to | Read | Example configuration |
|---|---|---|
| Run a proxy and limit what a device can reach | [Local proxy and access rules](docs/tutorial/README.md) | [Client](examples/client.toml) · [Server](examples/server.toml) |
| Serve AnyTLS, VLESS or Hysteria 2 | Notes in each file | [AnyTLS](examples/server-anytls.toml) · [VLESS REALITY](examples/server-vless-reality.toml) · [Hysteria 2](examples/server-hysteria2.toml) |
| Connect to those servers, or capture all traffic | Notes in each file | [AnyTLS](examples/client-anytls.toml) · [VLESS](examples/client-vless.toml) · [Hysteria 2](examples/client-hysteria2.toml) · [TUN](examples/client-tun.toml) |
| Choose a private network per account, or connect devices | [Accounts and networks](docs/NETWORKS.zh-CN.md) (zh) | [Account routing](examples/account-routing.toml) · [VPN upstreams](examples/vpn-upstreams.toml) |
| Accept standard VPN clients | [WireGuard](docs/WIREGUARD.zh-CN.md) (zh) · [IKEv2/IPsec](docs/IPSEC.zh-CN.md) (zh, experimental) | [IKEv2](examples/ikev2.toml) |
| Hand out device profiles with a link | [Enrollment](docs/ENROLLMENT.zh-CN.md) (zh) | [enrollment](examples/enrollment/) |
| Connect two ends behind NAT | [Hysteria 2 Realms](docs/REALMS.zh-CN.md) (zh) · [Peer paths API](PEER.md) | |
| Share a port with a website | [Share a UDP port](docs/http3.md) · [Full steps](https://github.com/tauCloud/tauEDGE/blob/main/docs/tutorial/shared-port.md) | [site-wave](examples/site-wave.toml) |
| Set quotas, report usage, manage locally | [Account sync](https://github.com/tauCloud/tauEDGE/blob/main/docs/CONTROL.md) (zh) · [Management API](https://github.com/tauCloud/tauEDGE/blob/main/docs/MANAGEMENT.md) (zh) | [proxy-access](examples/proxy-access.toml) |

The passwords, keys and certificates in the examples are public. Replace them before deploying.

This is [0.1.0 Alpha 3](RELEASE_NOTES.md), a testing preview. Back up configuration, device records, leases and usage data before upgrading.

## Related projects

[tauEDGE](https://github.com/tauCloud/tauEDGE) handles websites and public forwarding, and can sit in front of tauWAVE. Proxy and VPN protocols come from [tauTIDE](https://github.com/tauCloud/tauTIDE) and the IP stack from [tauFIN](https://github.com/tauCloud/tauFIN). Build with `--tunnels=enabled --port_dir=../tauPORT` to include the tunnels of [tauPORT](https://github.com/tauCloud/tauPORT).

To use tauWAVE as a C++ library, start with the [address pools](include/tau/wave/vnet/addressing.hpp), the [switch table](include/tau/wave/vnet/switch.hpp) and [peer paths](include/tau/wave/peer_path.hpp).

## License

[AGPL-3.0-only](LICENSE) or a [commercial license](LICENSING.md). The code was first extracted from [tauEDGE bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6). Earlier publications keep their original terms.

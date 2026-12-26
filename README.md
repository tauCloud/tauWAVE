# tauWAVE

[0.1.0 Alpha 2](RELEASE_NOTES.md) is a testing preview.

**Wide-area Access and Virtualization Engine**

The standalone `tau_wave_vnet` library assigns stable dual-stack addresses, isolates accounts with overlapping addresses, and checks device and subnet permissions for packet switching and node egress. Use `<tau/wave/vnet/addressing.hpp>` and `<tau/wave/vnet/switch.hpp>`. The [optional peer adapter](include/tau/wave/peer_path.hpp) uses PACE and [tauTIDE](https://github.com/tauCloud/tauTIDE) datagrams in integrated builds.

## Runtime

`tauwave` runs proxy inbounds and outbounds, WireGuard and IKEv2/IPsec clients and responders, TUN, device enrollment, subscriptions, leases and account-scoped virtual networks. The control plane applies account policies and quotas and exposes usage counters, period snapshots and reporting. Pricing, invoices and payments stay external.

The [runtime](runtime/edge) preserves the C++ namespace, configuration and CLI used by existing EDGE deployments. Server and client use the same executable. Web, CDN and public forwarding listeners are supplied by [tauEDGE](https://github.com/tauCloud/tauEDGE) when embedding the runtime. A separately running gateway can forward opaque TCP/UDP traffic to a WAVE listener.

## Build and test

Use Xmake 3, a C++23 compiler and sibling [tauFIN](https://github.com/tauCloud/tauFIN/tree/v0.1.0-alpha.2) and [tauTIDE](https://github.com/tauCloud/tauTIDE/tree/v0.1.0-alpha.2) checkouts at `v0.1.0-alpha.2`. Override their paths with `--fin_dir` and `--tide_dir`. PACE is pinned to 1.3.4.

```sh
xmake f -c -m debug -y
xmake build -a
xmake test
xmake run tauwave --features
xmake run tauwave check -c "$PWD"/examples/client.toml
xmake run tauwave run -c "$PWD"/examples/client.toml
```

Use `--tunnels=enabled --port_dir=../tauPORT` for native and frp tunnels. The default build has no PORT dependency. Use `tauwave --help` for device enrollment, VNet, credential generation and offline usage management. Existing EDGE access configurations work without renaming fields. Separate gateway-specific listeners before running a standalone WAVE profile.

The [server example](examples/server.toml) only allows authenticated access to a loopback TCP service on port 8080. Run `tauwave check -c examples/server.toml` first. Both samples bind to loopback and use port 1080, so run them separately. A co-located EDGE can forward encrypted connections to WAVE for termination. Do not send plaintext SOCKS credentials across an untrusted network.

The default `tauwave --features` output is `tauwave wave tide tun`. With embedded tunnels it adds `port`. These flags describe compiled capabilities. They do not indicate which services are running.

The standalone binary includes FIN on both clients and servers. VNet uses FIN packet parsing for forwarding and WireGuard can use its user-space stack for server-side Internet egress. Opening a client TUN device requires an explicit configuration.

## Licensing

[AGPL-3.0-only](LICENSE) or a [separate commercial license](LICENSING.md).


The first extraction comes from [tauEDGE at bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6). Earlier publications retain their original terms.

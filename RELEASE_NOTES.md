# tauWAVE 0.1.0 Alpha 2

Run proxy, VPN and virtual network services in a standalone `tauwave` process. A separate tauEDGE gateway can forward connections to it. Back up configuration, device, lease and usage state before testing an upgrade.

## Changes since [Alpha 1](https://github.com/tauCloud/tauWAVE/releases/tag/v0.1.0-alpha.1)

- `tauwave --features` reports the compiled services. The enrollment page and downloaded configuration now use the standalone product name.
- The [server example](https://github.com/tauCloud/tauWAVE/blob/v0.1.0-alpha.2/examples/server.toml) allows one authenticated device to access a loopback TCP service on port 8080. Other destinations are blocked.
- AnyTLS clients load custom CA certificates when the pipeline is built and share the resulting trust store across workers. An empty CA file fails configuration checks.
- The shared runtime supports a gateway build with optional AnyTLS egress. A gateway can use that client without running WAVE proxy listeners. PORT and its configuration are only included when explicitly enabled.

## Build and verify

Use Xmake 3 and a C++23 compiler. Place [tauFIN](https://github.com/tauCloud/tauFIN/tree/v0.1.0-alpha.2) and [tauTIDE](https://github.com/tauCloud/tauTIDE/tree/v0.1.0-alpha.2) next to this checkout. The source bundle includes those sibling directories. Verify it against `SHA256SUMS` before extraction. PACE is pinned to 1.3.4.

```sh
xmake f -c -m release -y
xmake build -a -y
xmake test
xmake run tauwave --version
xmake run tauwave --features
xmake run tauwave check -c "$PWD"/examples/server.toml
```

The default build reports `tauwave wave tide tun`. Server-side VNet forwarding uses FIN packet parsing and optional WireGuard Internet egress uses FIN's user-space stack. A client TUN device is opened only when configured. To embed tunnels, also check out [tauPORT](https://github.com/tauCloud/tauPORT/tree/v0.1.0-alpha.2) alongside WAVE and configure with `--tunnels=enabled`.

IKEv2 remains experimental. APIs and configuration may change before stable release. AGPL-3.0-only with a separate commercial option. See the [build and licensing guide](https://github.com/tauCloud/tauWAVE/blob/v0.1.0-alpha.2/README.md).

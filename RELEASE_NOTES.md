# tauWAVE 0.1.0 Alpha 3

Back up configuration, device, lease and usage state before testing an upgrade. Existing Hysteria 2 listeners keep their behavior unless HTTP/3 sharing is enabled.

## Changes since [Alpha 2](https://github.com/tauCloud/tauWAVE/releases/tag/v0.1.0-alpha.2)

- A Hysteria 2 listener can now [share its UDP port with an HTTP/3 site](https://github.com/tauCloud/tauWAVE/blob/v0.1.0-alpha.3/README.md#share-one-udp-port-with-an-http3-site). Enable `http3_gateway` to stream public site requests to a separate, dedicated EDGE HTTP listener on loopback. WAVE terminates QUIC and retains `POST /auth`, including failed attempts.
- WAVE filters Hysteria credentials and untrusted forwarding fields before forwarding website requests, including requests using the existing proxy masquerade option.
- Replacing or removing the HTTP endpoint restarts its QUIC listener. Invalid reloads preserve the previous configuration. Loopback forwarding cannot be combined with obfuscation, realm rendezvous, inline sites or masquerade responses.
- The shared runtime exposes the local region to EDGE and resolves directory and verification key paths relative to their configuration file. Directory-selected HTTP origins remain restricted to direct connections in a standalone gateway.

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

IKEv2 remains experimental. APIs and configuration may change before stable release. AGPL-3.0-only with a separate commercial option. See the [build and licensing guide](https://github.com/tauCloud/tauWAVE/blob/v0.1.0-alpha.3/README.md).

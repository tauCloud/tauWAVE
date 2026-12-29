# tauWAVE

[0.1.0 Alpha 3](RELEASE_NOTES.md) is a testing preview.

**Wide-area Access and Virtualization Engine**

The standalone `tau_wave_vnet` library assigns stable dual-stack addresses, isolates accounts with overlapping addresses, and checks device and subnet permissions for packet switching and node egress. Use `<tau/wave/vnet/addressing.hpp>` and `<tau/wave/vnet/switch.hpp>`. The [optional peer adapter](include/tau/wave/peer_path.hpp) uses PACE and [tauTIDE](https://github.com/tauCloud/tauTIDE) datagrams in integrated builds.

## Runtime

`tauwave` runs proxy inbounds and outbounds, WireGuard and IKEv2/IPsec clients and responders, TUN, device enrollment, subscriptions, leases and account-scoped virtual networks. The control plane applies account policies and quotas and exposes usage counters, period snapshots and reporting. Pricing, invoices and payments stay external.

The [runtime](runtime/edge) preserves the C++ namespace, configuration and CLI used by existing EDGE deployments. Server and client use the same executable. Run [tauEDGE](https://github.com/tauCloud/tauEDGE) separately for websites, caching and public forwarding. It can forward opaque TCP or UDP traffic to WAVE.

## Share one UDP port with an HTTP/3 site

WAVE terminates QUIC and TLS for both protocols. Add this line to a `type = "hysteria2"` inbound, before `[inbound.tls]`. Keep the existing users and use a certificate valid for the website.

```toml
http3_gateway = "127.0.0.1:8080"
```

Run a dedicated cleartext HTTP listener in EDGE on the same host. For example, add the following inbound to its gateway configuration and put the site's `index.html` in `www` next to that file.

```toml
[[inbound]]
tag = "local-site"
type = "reverse_proxy"
listen = "127.0.0.1:8080"
files = {root = "www"}
```

WAVE can own the public UDP port directly. If EDGE owns it, configure an EDGE `udp` inbound to forward datagrams to the WAVE listener on another local UDP port. Only one process binds the public UDP address. EDGE can serve HTTPS on the same **TCP** port.

The setting is off by default. Only `127.0.0.1:port` and `[::1]:port` with a nonzero port are accepted. Choose a listener dedicated to public HTTP traffic. Anyone who can reach the UDP socket can request site content. Do not point it at a management API. EDGE sees the loopback peer. WAVE preserves Host, path, query, body and ordinary application credentials and removes Hysteria and client-supplied forwarding fields.

`POST /auth` is reserved for Hysteria 2 on all hosts. Invalid authentication returns 404 without contacting the website. A successful login hands the connection to Hysteria 2. Sharing excludes `obfs`, `realm`, `masquerade` and inline website routes. Changing or removing `http3_gateway` on reload restarts that QUIC listener and clients must reconnect. Invalid settings leave the running configuration unchanged.

## Build and test

Use Xmake 3, a C++23 compiler and sibling [tauFIN](https://github.com/tauCloud/tauFIN/tree/v0.1.0-alpha.2) and [tauTIDE](https://github.com/tauCloud/tauTIDE/tree/v0.1.0-alpha.2) checkouts at `v0.1.0-alpha.2`. Override their paths with `--fin_dir` and `--tide_dir`. PACE is pinned to 1.3.11.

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

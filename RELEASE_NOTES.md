# tauWAVE 0.1.0 Alpha 1

Run a standalone proxy and virtual network node with `tauwave`. Includes client and server protocol adapters, TUN, WireGuard and experimental IKEv2, device enrollment, per-account virtual networks, leases and traffic controls. Pricing and payments belong to the external backend.

Uses PACE 1.3.4. Configure `--tunnels=enabled` to add tauPORT at the same tag. Use tauEDGE to publish a website or forward traffic to a separate WAVE process. Back up device and usage state before testing an upgrade.

AGPL-3.0-only with separate commercial terms. See LICENSING.md and the licenses of linked components.

## Build from source

Place [tauFIN](https://github.com/tauCloud/tauFIN/tree/v0.1.0-alpha.1) and [tauTIDE](https://github.com/tauCloud/tauTIDE/tree/v0.1.0-alpha.1) next to this checkout. The source bundle already includes the required sibling directories.

Use Xmake 3 and a C++23 compiler. From the tauWAVE directory run

```sh
xmake f -c -m release -y
xmake build -a -y
xmake test
```

Verify the source bundle against `SHA256SUMS`. Interfaces and configuration may change before stable release. [Build and integration guide](https://github.com/tauCloud/tauWAVE/blob/v0.1.0-alpha.1/README.md).

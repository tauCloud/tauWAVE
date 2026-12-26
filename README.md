# tauWAVE

**Wide-area Access and Virtualization Engine**

The standalone `tau_wave_vnet` library assigns stable dual-stack addresses, isolates accounts with overlapping addresses, and checks device and subnet permissions for packet switching and node egress. Use `<tau/wave/vnet/addressing.hpp>` and `<tau/wave/vnet/switch.hpp>`. The [optional peer adapter](include/tau/wave/peer_path.hpp) uses PACE and [tauTIDE](https://github.com/tauCloud/tauTIDE) datagrams in integrated builds.

Proxy and VPN client/server orchestration, identity, enrollment, subscriptions, quotas and usage reporting still run in [tauEDGE](https://github.com/tauCloud/tauEDGE) during migration. WAVE will expose controls and measurements to external billing systems. Pricing, invoices and payments stay outside WAVE. Reverse tunnel and frp support will use [tauPORT](https://github.com/tauCloud/tauPORT) optionally.

## Build and test

Use Xmake 3 or later and a C++23 compiler. Clone [tauFIN](https://github.com/tauCloud/tauFIN) next to this repository or pass `--fin_dir=/path/to/tauFIN` to the configuration command.

```sh
xmake f -m debug -y
xmake build -a
xmake test
```

## Licensing

[AGPL-3.0-only](LICENSE) or a [separate commercial license](LICENSING.md).


The first extraction comes from [tauEDGE at bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6). Earlier publications retain their original terms.

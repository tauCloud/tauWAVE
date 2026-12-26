# tauWAVE

**Wide-area Access and Virtualization Engine**

tauWAVE brings proxy clients and servers, VPN services and account-scoped virtual networks together. It is designed to run independently or behind [tauEDGE](https://github.com/tauCloud/tauEDGE), where one gateway can forward connections to tauWAVE while also serving websites and other services.

## Scope

- Manage user accounts, device enrollment, subscriptions, traffic quotas and usage.
- Apply access policy, select outbound routes and connect authorized devices across virtual networks.
- Use [tauTIDE](https://github.com/tauCloud/tauTIDE) for protocol sessions and [tauFIN](https://github.com/tauCloud/tauFIN) for virtual interfaces and packet processing.

Reverse tunnels through tauPORT are an optional integration. Direct connections do not require a tunnel service.

## Status

This repository is being prepared for extraction. The current [services](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6/edge/services) and [node integration](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6/edge/node) live in tauEDGE. No standalone tauWAVE release has been published.

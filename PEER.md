# Peer paths

[简体中文](PEER.zh-CN.md) · [tauWAVE](README.md) · [C++ interface](include/tau/wave/peer_path.hpp)

Include `<tau/wave/peer_path.hpp>` and use the `tau::wave` namespace. The `tau_wave_peer` target requires a parent project providing `tau_transfer_core` and PACE with P2P support.

## Gather an offer

Call `peer_offer::gather` on a concretely bound socket with trusted numeric STUN servers and optionally an IPv4 TURN server. Send only `offer.local` over authenticated signaling. Keep the offer until negotiation, or explicitly release its TURN allocation if abandoning it. The same direct socket is used for gathering, checks and traffic.

## Establish a path

Pass the remote description, independent list of permitted numeric endpoints (canonical spelling and exact ports), opposite ICE roles and a finite setup deadline in `peer_grant`. Use `peer_path<Peer>::open` inside a live task group. The group owns the ICE reader. The optional relay factory is called only after connectivity timeout within the grant and parent deadlines. Authorize the relay independently. The returned session filters the logical peer on both paths.

## Account for traffic and release the path

Use `route()` for accounting and `shutdown()` for graceful TURN release. After a network change, exchange fresh offers and grants on both sides before `restart`. Reopen application relays separately.

## Verify the peer

ICE checks confirm reachability. Protect all application datagrams with an authenticated protocol such as QUIC. An expired grant blocks establishment. The signaling owner must close active paths on revocation. The adapter uses the [PACE 1.3.3 endpoint policy](https://github.com/TabNahida/PACE/issues/71) for each nomination and restart. ICE checks and responses, including peer-reflexive and TURN paths, require a matching IP and port. The adapter also checks the original offer and the final pair.

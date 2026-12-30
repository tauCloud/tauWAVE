# Share an HTTP/3 site with Hysteria 2

[简体中文](http3.zh-CN.md) · [tauWAVE](../README.md) · [Local tutorial](tutorial/README.md)

WAVE terminates QUIC and TLS for both protocols. EDGE serves public website requests over a dedicated loopback HTTP listener. Only one process binds the public UDP address.

![WAVE handles Hysteria 2 itself and sends website requests to EDGE over loopback](diagrams/http3.svg)

## Choose a socket owner

WAVE may own the public UDP socket directly. Alternatively, EDGE can forward datagrams from its `udp` inbound to WAVE on another local UDP port. EDGE may serve HTTPS over TCP on the same public port number in either arrangement.

## Start the site in EDGE

Add this inbound to the gateway configuration. Put the site's `index.html` in `www` next to the TOML file. Keep that directory limited to public content.

```toml
[[inbound]]
tag = "local-site"
type = "reverse_proxy"
listen = "127.0.0.1:8080"
files = { root = "www" }
```

After starting EDGE, check the public page locally before enabling sharing.

```sh
curl --noproxy '*' -fsS http://127.0.0.1:8080/
```

## Configure the WAVE listener

Add the following setting directly to an existing `[[inbound]]` of type `hysteria2`, before `[inbound.tls]` or nested user tables. Retain the existing users and use a certificate valid for the website hostname.

```toml
http3_gateway = "127.0.0.1:8080"
```

Sharing defaults to off. Acceptable targets are `127.0.0.1:port` and `[::1]:port` with a nonzero port. This setting excludes `obfs`, `realm`, `masquerade` and inline site routes. Check the complete configuration with `tauwave check -c wave.toml`, substituting your filename.

## What reaches the website?

- WAVE reserves `POST /auth` on every host. Failed authentication returns 404 without contacting the site. A successful login hands the connection to Hysteria 2.
- Website requests retain the host, path, query, body and ordinary application credentials. WAVE removes Hysteria-specific and client-supplied forwarding fields. EDGE sees a loopback peer.
- Anyone who can reach the UDP listener can request site content. Never point `http3_gateway` at a management API.
- Changing or removing this setting on reload restarts the QUIC listener. Clients must reconnect. Invalid settings leave the active configuration unchanged.

See [the EDGE listener](https://github.com/tauCloud/tauEDGE/blob/main/examples/site-and-gateway.toml) and [the matching WAVE profile](https://github.com/tauCloud/tauEDGE/blob/main/examples/site-wave.toml) for a complete example using local HTTP port 18446. The two files must agree on that port.

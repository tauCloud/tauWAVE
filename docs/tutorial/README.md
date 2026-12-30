# Follow a request through tauWAVE

[简体中文](README.zh-CN.md) · [Project home](../../README.md) · [Shared HTTP/3](../http3.md)

One process will serve a page on port 8080. A second process will accept SOCKS5 and HTTP CONNECT on port 1080. Compare three paths to the same page, then read a policy that limits which device can reach it.

Use Linux or macOS with a POSIX shell, curl and Python 3.9 or newer. Start all three terminals at the repository root. Use an ordinary user account. The lab uses loopback only and leaves the system proxy, routes and TUN devices untouched.

## 1. Prepare the executable

**Terminal A** · If `tauwave` is on your `PATH`, run `WAVE=$(command -v tauwave)` and skip the build. Otherwise install Git, Xmake 3 and a C++23 toolchain. The commands below use the FIN, TIDE and registry revisions tested with WAVE commit `58d089d` and PACE 1.4.1.

Start with a clean WAVE checkout. Run the clone commands once. Keep `TAUCLOUD_LOCAL` exported for later Xmake commands in this terminal.

```sh
export TAUCLOUD_LOCAL="$PWD/build/inputs"
mkdir -p "$TAUCLOUD_LOCAL"
for repo in tauFIN tauTIDE tauRepo
do
  git clone --no-checkout "https://github.com/tauCloud/$repo.git" "$TAUCLOUD_LOCAL/$repo"
done
git -C "$TAUCLOUD_LOCAL/tauFIN" checkout --detach d70aa094fdcb4401d7f848c3ceaffc6a7a54f060
git -C "$TAUCLOUD_LOCAL/tauTIDE" checkout --detach a0a5ec3aefb171a6cbf5aaae0a44c412e92a9c6d
git -C "$TAUCLOUD_LOCAL/tauRepo" checkout --detach 1dc7b795ba8f2af410d3f49719e8ed2cbe3522a9
xmake f -P . -c -m release --fin_dir="$TAUCLOUD_LOCAL/tauFIN" --tide_dir="$TAUCLOUD_LOCAL/tauTIDE" -y
xmake build -P . -j 3 -y tauwave
WAVE=$(find "$PWD/build" -type f -name tauwave -print -quit)
```

The default sibling paths are `../tauFIN` and `../tauTIDE`. Here `--fin_dir` and `--tide_dir` select local copies under `build/inputs`. `TAUCLOUD_LOCAL` points to the parent of the `tauRepo` recipe directory. If multiple builds exist, set `WAVE` to the absolute path of the one you intend to test.

Check the binary and both configurations before starting a process.

```sh
"$WAVE" --features
"$WAVE" check -c examples/client.toml
"$WAVE" check -c examples/server.toml
```

The default build reports `tauwave wave tide tun`. The checks report one inbound each, with one outbound in [client.toml](../../examples/client.toml) and two in [server.toml](../../examples/server.toml). These checks do not open a listener.

## 2. Compare three paths

**Terminal B** · Serve only a temporary page. Leave this process running.

```sh
site=$(mktemp -d)
printf '%s\n' 'hello from wave' > "$site/index.html"
python3 -m http.server 8080 --bind 127.0.0.1 --directory "$site"
```

**Terminal A** · Start the mixed listener. Look for `mixed inbound listening on 127.0.0.1:1080`. The sample has no authentication. Keep the loopback address.

```sh
"$WAVE" run -c examples/client.toml
```

**Terminal C** · Try the origin directly, then use SOCKS5 and finally HTTP CONNECT.

```sh
curl --noproxy '*' -fsS http://127.0.0.1:8080/
curl --noproxy '' -fsS --proxy socks5://127.0.0.1:1080 http://127.0.0.1:8080/
curl --noproxy '' -fsS --proxy http://127.0.0.1:1080 --proxytunnel http://127.0.0.1:8080/
```

Each command prints `hello from wave`. Terminal B should show three successful GET requests. The first command ignores any configured proxy. The empty `--noproxy` value in the next two prevents a local `NO_PROXY` rule from bypassing your chosen listener.

Stop A with Ctrl+C and repeat the first two requests in C. The direct request still succeeds. The second should fail to connect to port 1080. This confirms which path used WAVE. Stop B with Ctrl+C.

## 3. Read the server policy

![Compare the mixed client listener with a server listener that requires a matching account and device.](../diagrams/access.svg)

The examples use the same loopback port, so they run separately. Open [server.toml](../../examples/server.toml) and read the rule in three steps.

1. `[[inbound.users]]` associates the example user with account `team` and device `laptop`. The account permits 16 sessions and the user permits 8.
2. `[[route.rules]]` requires the `office-proxy` inbound, TCP, that account and device, IP `127.0.0.1/32` and port `8080`. The matching outbound is `local-service`.
3. `[route]` sets `final = "deny"`. An unmatched destination reaches the `block` outbound.

The example password is public. Replace it before deployment. Keep plaintext SOCKS credentials off untrusted networks. For the next step, see [peer paths](../../PEER.md) or [sharing HTTP/3 with EDGE](../http3.md).

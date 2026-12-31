# Build tauWAVE from source

[简体中文](BUILD.zh-CN.md) · [Local proxy](tutorial/README.md) · [tauWAVE](../README.md)

Start in the repository root on Linux or macOS. If `tauwave` is on your `PATH`, run `WAVE=$(command -v tauwave)` and skip the build. Otherwise install Git, Xmake 3 and a C++23 toolchain. The commands below use the tauFIN, tauTIDE and registry revisions tested with tauWAVE commit `58d089d` and PACE 1.4.1.

Start with a clean tauWAVE checkout. Run the clone commands once. Keep `TAUCLOUD_LOCAL` exported for later Xmake commands in this terminal.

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

## Check the build

Check the binary and both configurations before starting a process.

```sh
"$WAVE" --features
"$WAVE" check -c examples/client.toml
"$WAVE" check -c examples/server.toml
```

The default build reports `tauwave wave tide tun`. The checks report one inbound each, with one outbound in [client.toml](../examples/client.toml) and two in [server.toml](../examples/server.toml). These checks do not open a listener.

Then run the [local proxy](tutorial/README.md) demo with the program you just built.

```sh
python3 -I -B examples/loopback.py --wave "$WAVE"
```

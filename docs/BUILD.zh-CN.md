# 从源码构建 tauWAVE

[English](BUILD.md) · [本机代理](tutorial/README.zh-CN.md) · [tauWAVE](../README.zh-CN.md)

在 Linux 或 macOS 的仓库根目录执行命令。`PATH` 中已有 `tauwave` 时运行 `WAVE=$(command -v tauwave)`，跳过构建。否则先安装 Git、Xmake 3 和 C++23 工具链。下列命令使用与 tauWAVE 提交 `58d089d` 和 PACE 1.4.1 一起验证的 tauFIN、tauTIDE 和配方仓库版本。

从干净的 tauWAVE 检出目录开始。克隆命令只需执行一次。在此终端中继续使用 Xmake 时，请保留 `TAUCLOUD_LOCAL` 环境变量。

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

默认依赖路径为 `../tauFIN` 与 `../tauTIDE`。这里通过 `--fin_dir` 和 `--tide_dir` 选择 `build/inputs` 下的本地副本，`TAUCLOUD_LOCAL` 指向配方目录 `tauRepo` 的上级目录。如果存在多个构建，请把 `WAVE` 设为目标程序的绝对路径。

## 检查构建结果

启动前核对程序与两份配置。

```sh
"$WAVE" --features
"$WAVE" check -c examples/client.toml
"$WAVE" check -c examples/server.toml
```

默认构建输出 `tauwave wave tide tun`。两份配置各有一个入口，[client.toml](../examples/client.toml) 有一个出站，[server.toml](../examples/server.toml) 有两个出站。检查配置时尚未打开监听器。

再用刚才的程序运行[本机代理](tutorial/README.zh-CN.md)的演示脚本。

```sh
python3 -I -B examples/loopback.py --wave "$WAVE"
```

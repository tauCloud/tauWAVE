# 跟踪一次经过 tauWAVE 的请求

[English](README.md) · [项目首页](../../README.zh-CN.md) · [共享 HTTP/3](../http3.zh-CN.md)

用一个进程在 8080 端口提供页面，另一个进程在 1080 端口接收 SOCKS5 和 HTTP CONNECT。先对比访问同一页面的三条路径，再阅读一份限制设备访问范围的配置。

使用 Linux 或 macOS，准备 POSIX shell、curl 和 Python 3.9 或更新版本。在三个终端中都进入仓库根目录，使用普通用户运行。练习只用回环地址，不修改系统代理、路由或 TUN 设备。

## 1. 准备可执行文件

**终端 A** · `PATH` 中已有 `tauwave` 时运行 `WAVE=$(command -v tauwave)`，跳过构建。否则先安装 Git、Xmake 3 和 C++23 工具链。下列命令使用与 WAVE 提交 `58d089d` 和 PACE 1.4.1 一起验证的 FIN、TIDE 和配方仓库版本。

从干净的 WAVE 检出目录开始。克隆命令只需执行一次。在此终端中继续使用 Xmake 时，请保留 `TAUCLOUD_LOCAL` 环境变量。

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

启动前核对程序与两份配置。

```sh
"$WAVE" --features
"$WAVE" check -c examples/client.toml
"$WAVE" check -c examples/server.toml
```

默认构建输出 `tauwave wave tide tun`。两份配置各有一个入口，[client.toml](../../examples/client.toml) 有一个出站，[server.toml](../../examples/server.toml) 有两个出站。检查配置时尚未打开监听器。

## 2. 对比三条访问路径

**终端 B** · 只提供一个临时页面，保持此进程运行。

```sh
site=$(mktemp -d)
printf '%s\n' 'hello from wave' > "$site/index.html"
python3 -m http.server 8080 --bind 127.0.0.1 --directory "$site"
```

**终端 A** · 启动混合入口。日志应出现 `mixed inbound listening on 127.0.0.1:1080`。示例没有认证，请保留回环监听地址。

```sh
"$WAVE" run -c examples/client.toml
```

**终端 C** · 依次测试直连、SOCKS5 和 HTTP CONNECT。

```sh
curl --noproxy '*' -fsS http://127.0.0.1:8080/
curl --noproxy '' -fsS --proxy socks5://127.0.0.1:1080 http://127.0.0.1:8080/
curl --noproxy '' -fsS --proxy http://127.0.0.1:1080 --proxytunnel http://127.0.0.1:8080/
```

每条命令都应输出 `hello from wave`，终端 B 应记录三次成功的 GET 请求。第一条命令忽略已有代理设置。后两条命令为 `--noproxy` 指定空值，避免本机 `NO_PROXY` 规则让请求绕过测试入口。

在 A 按 Ctrl+C，再从 C 重试前两条请求。直连仍成功，第二条应提示无法连接 1080。这样能确认哪条路径经过 WAVE。最后在 B 按 Ctrl+C 停止网页服务。

## 3. 读懂服务端策略

![比较客户端混合入口与按账号和设备授权的服务端入口。](../diagrams/access.svg)

两份示例都占用同一个回环端口，请分别运行。打开 [server.toml](../../examples/server.toml)，按以下三步读规则。

1. `[[inbound.users]]` 把示例用户关联到账号 `team` 和设备 `laptop`。账号最多 16 个会话，该用户最多 8 个。
2. `[[route.rules]]` 同时要求 `office-proxy` 入口、TCP、上述账号和设备、IP `127.0.0.1/32` 及端口 `8080`。匹配后使用 `local-service` 出站。
3. `[route]` 设置 `final = "deny"`，未匹配的目标交给 `block` 出站。

示例密码已公开，部署前请更换。不要通过不可信网络明文发送 SOCKS 凭据。下一步可阅读[设备直连](../../PEER.zh-CN.md)或[与 EDGE 共享 HTTP/3](../http3.zh-CN.md)。

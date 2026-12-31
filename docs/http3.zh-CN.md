# 让 HTTP/3 网站和 Hysteria 2 共用 UDP 端口

[English](http3.md) · [tauWAVE](../README.zh-CN.md) · [本机代理](tutorial/README.zh-CN.md)

HTTP/3 和 Hysteria 2 都是 QUIC，一个 UDP 端口只能交给一个进程处理。做法是由 tauWAVE 接收全部 UDP 流量，再把网站请求通过本机 HTTP 交给 tauEDGE。

想从头搭一遍，见[网站与代理共用端口](https://github.com/tauCloud/tauEDGE/blob/main/docs/tutorial/shared-port.zh-CN.md)。这里说明两边的设置和限制。

![tauWAVE 自行处理 Hysteria 2，通过回环 HTTP 把网站请求交给 tauEDGE](diagrams/http3.zh-CN.svg)

## 确定谁监听公网端口

tauWAVE 可以直接监听公网 UDP。也可以由 tauEDGE 的 `udp` 入口转发数据报到本机另一个 tauWAVE UDP 端口。两种方式下，tauEDGE 都能在相同公网端口号上用 TCP 提供 HTTPS。

## 在 tauEDGE 上启动网站

在网关配置中添加以下入口。把网站的 `index.html` 放在 TOML 同级的 `www` 目录中。该目录只存放公开内容。

```toml
[[inbound]]
tag = "local-site"
type = "reverse_proxy"
listen = "127.0.0.1:8080"
files = { root = "www" }
```

启动 tauEDGE 后，从本机验证页面，再启用共享。

```sh
curl --noproxy '*' -fsS http://127.0.0.1:8080/
```

## 设置 tauWAVE 入口

在现有 `type = "hysteria2"` 的 `[[inbound]]` 表中添加下面这行，放在 `[inbound.tls]` 和嵌套用户表之前。保留已有用户，证书须与网站主机名匹配。

```toml
http3_gateway = "127.0.0.1:8080"
```

共享默认关闭。目标必须是 `127.0.0.1:端口` 或 `[::1]:端口`，端口不能为零。此设置不能与 `obfs`、`realm`、`masquerade` 或内嵌站点路由共用。将文件名替换为实际路径，用 `tauwave check -c wave.toml` 验证完整配置。

## 哪些请求会到达网站？

- tauWAVE 为所有主机保留 `POST /auth`。认证失败直接返回 404，不访问网站。成功后连接交给 Hysteria 2。
- 网站请求保留主机名、路径、查询串、正文及普通应用凭据。tauWAVE 移除 Hysteria 专用字段和客户端提供的转发字段。tauEDGE 看到的连接来自回环地址。
- 能访问该 UDP 入口的人都能请求网站内容。请勿将 `http3_gateway` 指向管理 API。
- 重载时更改或移除该设置会重启 QUIC 监听器，客户端需重连。设置无效时保留现有运行配置。

可对照 [tauEDGE 入口](https://github.com/tauCloud/tauEDGE/blob/main/examples/site-and-gateway.toml)与 [tauWAVE 配置](../examples/site-wave.toml)查看完整示例。该示例使用本机 HTTP 端口 18446，两份配置需要一致。

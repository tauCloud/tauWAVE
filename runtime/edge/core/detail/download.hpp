#pragma once

#include <pace/net/tcp.hpp>

#if defined(__APPLE__)
#include <sys/socket.h>

#include <TargetConditionals.h>
#endif

namespace tau::edge::detail
{
#if defined(__APPLE__) && TARGET_OS_OSX
inline constexpr bool desktop_mac = true;

// Darwin's default send queue can stall a TLS writer in the middle of a
// multi-record batch. Leave larger queues and all other listeners alone.
inline void prepare_proxy_sender(const pace::tcp::stream& client) noexcept
{
    constexpr int target = 512 * 1024;
    int current = 0;
    socklen_t length = sizeof(current);
    const auto fd = client.native_handle();
    if (::getsockopt(fd, SOL_SOCKET, SO_SNDBUF, &current, &length) == 0 && current < target)
    {
        // A system limit must not prevent the connection from being served.
        (void)::setsockopt(fd, SOL_SOCKET, SO_SNDBUF, &target, sizeof(target));
    }
}
#else
inline constexpr bool desktop_mac = false;

inline void prepare_proxy_sender(const pace::tcp::stream&) noexcept
{
}
#endif
} // namespace tau::edge::detail

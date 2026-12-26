#include <algorithm>
#include <chrono>
#include <format>
#include <map>
#include <stdexcept>
#include <utility>

#include <edge/core/detail/publishing.hpp>
#ifndef TAUEDGE_GATEWAY_ONLY
#include <edge/core/inbound/http.hpp>
#include <edge/core/inbound/mixed.hpp>
#include <edge/core/inbound/socks.hpp>
#endif
#include <edge/node/build.hpp>
#include <edge/node/credentials.hpp>
#include <edge/node/listeners.hpp>
#ifdef TAU_WITH_GATEWAY
#include <edge/services/gateway/asset_cache.hpp>
#include <edge/services/gateway/forwarder.hpp>
#include <edge/services/gateway/publisher.hpp>
#include <edge/services/gateway/tcp.hpp>
#include <edge/services/gateway/tls_passthrough.hpp>
#include <edge/services/gateway/udp.hpp>
#endif

namespace tau::edge::node
{
#ifdef TAU_WITH_GATEWAY
#include <edge/node/gateway_upstreams.inc>
#else
void check_web_options(const config::inbound_config&)
{
    throw std::invalid_argument("web listeners require tauEDGE");
}

upstream_table prepare_upstreams(const config::edge_config& next, const upstream_table&, const config::edge_config*)
{
    if (next.upstream && !next.upstream->empty())
    {
        throw std::invalid_argument("upstream groups require tauEDGE");
    }
    return {};
}

void activate_upstreams(upstream_table&, upstream_table, pace::task_group&)
{
}

#endif
listener_change compare_listener(config::inbound_config current, const config::inbound_config& next)
{
    // The node enforces limits before routing, including for sessions on existing authenticated transports.
    if (current.users && next.users && current.users->size() == next.users->size())
    {
        for (std::size_t i = 0; i < current.users->size(); ++i)
        {
            auto& old = (*current.users)[i];
            const auto& updated = (*next.users)[i];
            old.blocked = updated.blocked;
            old.max_sessions = updated.max_sessions;
            old.expires_at = updated.expires_at;
            old.uplink_bytes_per_second = updated.uplink_bytes_per_second;
            old.downlink_bytes_per_second = updated.downlink_bytes_per_second;
        }
    }
    // The router reads sniff settings from the generation, independently of the listening socket.
    current.sniff = next.sniff;
    current.sniff_override_destination = next.sniff_override_destination;
    current.sniff_timeout = next.sniff_timeout;
    if (current == next)
    {
        return listener_change::keep;
    }
    if (next.type == "tcp" || next.type == "udp")
    {
        current.target = next.target;
        current.upstream = next.upstream;
    }
    else if (config::is_publishing_inbound(next))
    {
        current.target = next.target;
        if (config::is_udp_listener(current) != config::is_udp_listener(next))
        {
            return listener_change::restart;
        }
        current.routes = next.routes;
        current.files = next.files;
        current.http3_port = next.http3_port;
        current.max_request_bytes = next.max_request_bytes;
        current.max_response_bytes = next.max_response_bytes;
        current.upstream_ca_file = next.upstream_ca_file;
        current.client_ca_file = next.client_ca_file;
        current.upstream_certificate_path = next.upstream_certificate_path;
        current.upstream_key_path = next.upstream_key_path;
        // Changing between cleartext and TLS must also retire existing cleartext connections.
        const auto tls = [](const auto& listener) { return listener.tls && listener.tls->enabled.value_or(true); };
        if (tls(current) == tls(next))
        {
            current.tls = next.tls;
        }
    }
    else if (next.type == "anytls" || next.type == "vless")
    {
        // A multiplexed transport authenticated under an old binding must never inherit a new identity.
        const auto bindings = [](const auto& users)
        {
            std::map<std::string, std::pair<std::string, std::string>> result;
            if (users)
            {
                for (const auto& user : *users)
                {
                    if (user.account_id)
                    {
                        result.emplace(user.name.value(), std::pair{*user.account_id, user.device_id.value_or("")});
                    }
                }
            }
            return result;
        };
        if (bindings(current.users) != bindings(next.users))
        {
            return listener_change::restart;
        }
        current.users = next.users;
    }
    return current == next ? listener_change::update : listener_change::restart;
}

std::unique_ptr<inbound> make_listener(
    pace::io_context& io,
    const config::inbound_config& settings,
    session_handler& handler,
    const upstream_table& upstreams
)
{
#ifdef TAU_WITH_GATEWAY
#include <edge/node/gateway_bind.inc>
#else
    (void)upstreams;
#endif
#ifndef TAUEDGE_GATEWAY_ONLY
    if (settings.type == "anytls")
    {
        return std::make_unique<anytls_inbound>(io, make_anytls_inbound_options(settings), handler);
    }
    if (settings.type == "vless")
    {
        return std::make_unique<vless_inbound>(io, make_vless_inbound_options(settings), handler);
    }
    if (settings.type == "hysteria2")
    {
        auto options = make_hysteria2_inbound_options(settings);
#ifdef TAU_WITH_GATEWAY
#include <edge/node/gateway_h3.inc>
#endif
        return std::make_unique<hysteria2_inbound>(io, std::move(options), handler);
    }
    if (settings.type == "mixed")
    {
        return std::make_unique<mixed_inbound>(io, make_proxy_inbound_options(settings), handler);
    }
    if (settings.type == "socks")
    {
        return std::make_unique<socks_inbound>(io, make_proxy_inbound_options(settings), handler);
    }
    if (settings.type == "http")
    {
        return std::make_unique<http_inbound>(io, make_proxy_inbound_options(settings), handler);
    }
#endif
    throw std::invalid_argument(std::format("unsupported listener type \"{}\"", settings.type));
}

std::function<void()> prepare_listener_update(
    inbound& running,
    const config::inbound_config& next,
    const upstream_table& upstreams
)
{
#ifdef TAU_WITH_GATEWAY
#include <edge/node/gateway_update.inc>
#else
    (void)upstreams;
#endif
#ifndef TAUEDGE_GATEWAY_ONLY
    if (auto* anytls = dynamic_cast<anytls_inbound*>(&running))
    {
        return [anytls, users = make_anytls_users(next)]
        {
            anytls->update_users(users);
            for (auto& worker : anytls->workers())
            {
                dynamic_cast<anytls_inbound&>(*worker).update_users(users);
            }
        };
    }
    if (auto* vless = dynamic_cast<vless_inbound*>(&running))
    {
        return [vless, users = make_vless_users(next)]() mutable
        {
            for (auto& worker : vless->workers())
            {
                dynamic_cast<vless_inbound&>(*worker).set_users(users);
            }
            vless->set_users(std::move(users));
        };
    }
#endif
    throw std::logic_error("listener does not support in-place updates");
}
} // namespace tau::edge::node

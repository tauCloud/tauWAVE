#include <algorithm>
#include <string>

#include <doctest/doctest.h>
#include <edge/config/config.hpp>
#include <edge/node/listeners.hpp>

namespace
{
namespace config = tau::edge::config;
namespace node = tau::edge::node;

TEST_CASE("HTTP/3 gateway sharing is optional, proxy-only and restarts the listener when changed")
{
    const auto parsed = config::parse(R"(
[node]
id = "shared"
services = ["proxy"]
[[inbound]]
tag = "quic"
type = "hysteria2"
listen = "127.0.0.1:8443/udp"
users = [{password="test"}]
[inbound.tls]
certificate_path = "server.pem"
key_path = "server.key"
)");
    REQUIRE(parsed);
    auto settings = *parsed;
    auto& inbound = settings.inbound.front();
    CHECK_FALSE(inbound.http3_gateway);
    CHECK(config::validate(settings).empty());
    const auto previous = inbound;
    inbound.http3_gateway = "127.0.0.1:8080";
    CHECK(config::validate(settings).empty());
    CHECK(node::compare_listener(inbound, inbound) == node::listener_change::keep);
    CHECK(node::compare_listener(previous, inbound) == node::listener_change::restart);
    CHECK(node::compare_listener(inbound, previous) == node::listener_change::restart);
    const auto ipv4 = inbound;
    inbound.http3_gateway = "[::1]:8081";
    CHECK(node::compare_listener(ipv4, inbound) == node::listener_change::restart);
    CHECK(config::validate(settings).empty());
    const auto serialized = config::to_toml(settings);
    REQUIRE(serialized);
    const auto restored = config::parse(*serialized);
    REQUIRE(restored);
    CHECK(restored->inbound.front().http3_gateway == inbound.http3_gateway);

    const auto rejected = [&]
    {
        const auto errors = config::validate(settings);
        CHECK(std::ranges::find(errors, "inbound[0].http3_gateway", &config::problem::path) != errors.end());
    };
    for (const auto* target :
         {"",
          "localhost:80",
          "127.0.0.1:0",
          "127.0.0.1:65536",
          "127.0.0.1:80/udp",
          "127.0.0.1:80@192.0.2.1:80",
          "http://127.0.0.1:80",
          "[::]:80",
          "[2001:db8::1]:80"})
    {
        CAPTURE(target);
        inbound.http3_gateway = target;
        rejected();
    }
    inbound = ipv4;
    inbound.masquerade.emplace().type = "string";
    rejected();
    inbound = ipv4;
    inbound.obfs = config::obfs_config{"salamander", "test"};
    rejected();
    inbound = ipv4;
    inbound.realm.emplace();
    rejected();
    inbound = ipv4;
    inbound.type = "anytls";
    rejected();
}
} // namespace

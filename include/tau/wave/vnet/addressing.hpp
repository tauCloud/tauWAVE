#pragma once

#include <cstdint>
#include <span>
#include <vector>

#include <tau/wave/vnet/switch.hpp>

namespace tau::wave::vnet
{
struct address_pool
{
    tau::tun::ip_prefix network;
    std::uint8_t account_prefix;
};

/// Assign every currently unnumbered device one IP per pool. Explicit addresses remain unchanged.
/// Previous automatic assignments reserve surviving accounts' prefixes and surviving devices' hosts first.
void assign_addresses(
    std::vector<device>& devices,
    std::span<const address_pool> pools,
    std::span<const device> previous = {}
);

namespace detail
{
[[nodiscard]] bool private_network(const tau::tun::ip_prefix& prefix) noexcept;
[[nodiscard]] bool reserved_host(const tau::tun::ip_address& ip, unsigned length) noexcept;
} // namespace detail
} // namespace tau::wave::vnet

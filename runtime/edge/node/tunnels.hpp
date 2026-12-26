#pragma once

#include <edge/config/config.hpp>
#include <tau/port/runtime.hpp>

namespace tau::edge::node
{
using port::activate_tunnels;
using port::tunnel_table;
using port::tunnel_update;
void check_tunnels(const config::edge_config&, std::vector<config::problem>&);
tunnel_update prepare_tunnels(const config::edge_config&, const tunnel_table&, const config::edge_config* = nullptr);
} // namespace tau::edge::node

#include <edge/core/log.hpp>
#include <edge/node/tunnels.hpp>
#include <tau/port/detail/support.hpp>

namespace tau::edge::node
{
namespace
{
port::configuration project(const config::edge_config& settings)
{
    return {{settings.node.id, settings.node.dual_stack}, settings.tunnel};
}
} // namespace

void check_tunnels(const config::edge_config& config, std::vector<config::problem>& problems)
{
    std::vector<port::problem> errors;
    port::check_tunnels(project(config), errors);
    for (auto& error : errors)
    {
        problems.push_back({std::move(error.path), std::move(error.message)});
    }
}

tunnel_update prepare_tunnels(
    const config::edge_config& next,
    const tunnel_table& active,
    const config::edge_config* before
)
{
    port::log::set_sink(
        [](port::log::level level, std::string_view message)
        {
            using severity = port::log::level;
            log::write(
                level == severity::debug  ? log::level::debug
                : level == severity::warn ? log::level::warn
                                          : log::level::info,
                message
            );
        }
    );
    if (!before)
    {
        return port::prepare_tunnels(project(next), active);
    }
    const auto previous = project(*before);
    return port::prepare_tunnels(project(next), active, &previous);
}
} // namespace tau::edge::node

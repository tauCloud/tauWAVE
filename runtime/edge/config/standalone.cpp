#include <edge/config/detail/checks.hpp>

namespace tau::edge::config::detail
{
void check_gateway(std::vector<problem>& out, const edge_config& config)
{
    if (config.upstream && !config.upstream->empty())
    {
        out.push_back({"upstream", "gateway upstreams require tauEDGE"});
    }
    for (std::size_t i = 0; i < config.inbound.size(); ++i)
    {
        const auto& entry = config.inbound[i];
        if (entry.target || entry.upstream || entry.routes || entry.files)
        {
            out.push_back({"inbound[" + std::to_string(i) + "]", "gateway routes require tauEDGE"});
        }
    }
}
} // namespace tau::edge::config::detail

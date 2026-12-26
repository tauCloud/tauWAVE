#include <edge/config/detail/checks.hpp>
#ifdef TAU_WITH_PORT
#include <tau/port/config.hpp>
#endif

namespace tau::edge::config::detail
{
void check_tunnels(std::vector<problem>& out, const std::vector<tunnel_config>& tunnels)
{
#ifdef TAU_WITH_PORT
    std::vector<port::problem> errors;
    port::check_settings(errors, tunnels);
    for (auto& error : errors)
    {
        out.push_back({std::move(error.path), std::move(error.message)});
    }
#else
    if (!tunnels.empty())
    {
        out.push_back({"tunnel", "this build does not include tauPORT"});
    }
#endif
}
} // namespace tau::edge::config::detail

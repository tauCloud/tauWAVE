local with_port = get_config("tunnels") == "enabled"

-- Shared node runtime. Gateway adapters are supplied by the embedding project.
-- The node composes services and routing. Only edge may use glaze.
target("tau_runtime")
    set_kind("static")
    add_files("edge/core/*.cpp", "edge/config/*.cpp", "edge/backend/*.cpp")
    if has_config("gateway_only") then
        remove_files("edge/config/protocols.cpp")
        add_files("edge/core/inbound/tcp_inbound.cpp")
        add_files("edge/core/outbound/block.cpp", "edge/core/outbound/direct.cpp", "edge/core/outbound/registry.cpp",
                  "edge/core/outbound/selector.cpp", "edge/core/outbound/urltest.cpp", "edge/core/outbound/proxy_io.cpp",
                  "edge/core/outbound/tls.cpp", "edge/core/outbound/vpn.cpp")
        add_files("edge/node/build.cpp", "edge/node/control.cpp", "edge/node/credentials.cpp", "edge/node/listeners.cpp", "edge/node/management.cpp", "edge/node/node.cpp", "edge/node/pipeline.cpp")
        add_deps("tau_endpoint", "tau_transfer_core", {public = true})
        if is_plat("windows", "mingw") then
            -- find_interface_index resolves adapter aliases via IP Helper.
            add_syslinks("iphlpapi", "ws2_32", {public = true})
            add_defines("_WIN32_WINNT=0x0A00")
        end
        if has_config("tide") then
            add_files("edge/core/outbound/anytls.cpp")
            add_deps("tau_gateway_tide", {public = true})
        end
    else
        add_files("edge/core/outbound/*.cpp", "edge/core/inbound/*.cpp", "edge/core/tun/*.cpp", "edge/node/*.cpp",
                  "edge/services/vpn/*.cpp", "edge/services/vnet/*.cpp")
        add_deps("tau_transfer", "tau_tun", "tau_wave_vnet", "tau_wave_peer", {public = true})
    end
    add_files("edge/route/*.cpp") -- routing rules, the router (session_handler), sniffing and the DNS client
    if with_port then
        add_defines("TAU_PORT_CONFIG", {public = true})
        add_defines("TAU_WITH_PORT", {public = true})
        add_files("edge/node/tunnels.cpp")
        add_deps("tau_port", {public = true})
    else
        remove_files("edge/node/tunnels.cpp", "edge/config/tunnel.cpp")
    end
    if has_config("gateway") then
        add_defines("TAU_WITH_GATEWAY", {public = true})
        remove_files("edge/config/standalone.cpp")
        add_files("$(projectdir)/edge/config/gateway.cpp", "$(projectdir)/edge/services/gateway/*.cpp")
        add_includedirs("$(projectdir)", {public = true})
    end
    add_includedirs(".", {public = true})
    add_packages("pace", "glaze", {public = true})
target_end()

target("tau_node_cli")
    set_kind("static")
    add_files("../app/main.cpp")
    if not has_config("gateway_only") then
        add_files("../app/enroll.cpp", "../app/vnet.cpp")
    end
    add_deps("tau_runtime", {public = true})
target_end()

if os.scriptdir() == os.projectdir() then
    set_project("tauwave")
    set_version("0.1.0-alpha.3")
    set_xmakever("3.0.0")

    add_rules("mode.debug", "mode.release", "mode.releasedbg")
    set_languages("cxx23")
    set_warnings("allextra")
    set_encodings("utf-8")
    if is_plat("windows") then
        add_cxxflags("/Zc:preprocessor", "/permissive-", "/Zc:lambda", "/Zc:__cplusplus")
        -- Use the same CRT for the application and its static dependencies in every mode.
        set_runtimes("MD")
    end
    if is_plat("android") then
        -- The node runtime and the shared libraries are static archives linked into libtauedge.so. The NDK compiles PIE by
        -- default, whose thread_local accesses (local-exec TLS) cannot be linked into a shared object.
        add_cxflags("-fPIC")
    end


    option("gateway", {default = false})
    option("tunnels", {default = "disabled", values = {"enabled", "disabled"}, showmenu = true, description = "Embed tauPORT"})
    option("tests", {default = true, showmenu = true, description = "Build unit tests"})
    option("fuzz", {default = false, showmenu = true, description = "Build the libFuzzer targets (clang)"})

    -- PACE's package recipe lives in tauCloud/tauRepo. For a local checkout set
    -- PACE_PACKAGE_SOURCEDIR=/path/to/PACE before `xmake f`.
    local checkout = os.getenv("TAUCLOUD_LOCAL")
    add_repositories(checkout and ("tau-local " .. path.join(checkout, "tauRepo"))
                              or "tau-repo https://github.com/tauCloud/tauRepo.git")
    add_requires("pace 1.3.10", {configs = {
        -- Optimize across QUIC transport and runtime boundaries on desktop macOS.
        lto = is_plat("macosx") and is_mode("release") or nil,
        cxxstandard = "cxx23", -- Match set_languages above. The PACE package defaults to cxx20.
        runtimes = is_plat("windows") and "MD" or nil, -- see set_runtimes above
        tls = true, crypto = "openssl", certificate_compression = "brotli",
        quic = true,
        http2 = true, http3 = true, websocket = true,
        dns = true, proxy = true, p2p = true,
    }})
    add_requireconfs("pace.brotli", {system = false, override = true, configs = {shared = false}})
    add_requires("glaze v9.1.0")
    if not has_config("gateway_only") then
        -- The EAP-TLS exporter needs PACE's exact OpenSSL headers and library.
        -- A second top-level require races the private dependency on clean installs.
        add_requireconfs("pace.openssl3", {override = true, private = false})
        -- PACE also exports crypto itself. GNU ld needs its static archive after libssl.
        add_linkorders("tau_runtime", "pace_runtime", "ssl", "crypto")
    end
    if has_config("tests") then
        add_requires("doctest")
    end

    option("fin_dir", {default = "../tauFIN", showmenu = true})
    option("tide_dir", {default = "../tauTIDE", showmenu = true})
    option("port_dir", {default = "../tauPORT", showmenu = true})
    local tide = get_config("tide_dir") or "../tauTIDE"
    local port = get_config("port_dir") or "../tauPORT"
    includes(get_config("fin_dir") or "../tauFIN")
    includes(path.join(tide, "tau_transfer"), path.join(tide, "tau_proxy"), path.join(tide, "tau_vpn"))
    if get_config("tunnels") == "enabled" then
        includes(port)
    end
    includes("runtime")
    target("tauwave")
        set_kind("binary")
        add_files("cli/main.cpp")
        add_deps("tau_node_cli")
        add_tests("config", {runargs = {"check", "-c", path.join(os.projectdir(), "examples", "client.toml")}})
        add_tests("server", {runargs = {"check", "-c", path.join(os.projectdir(), "examples", "server.toml")}})
        local features = get_config("tunnels") == "enabled" and "wave tide tun port" or "wave tide tun"
        add_tests("features", {runargs = "--features", pass_outputs = "tauwave " .. features .. "\n", plain = true})
        add_tests("version", {runargs = "--version", pass_outputs = "tauwave 0.1.0-alpha.3\n", plain = true})
    target_end()
    if has_config("tests") then
        target("tau_wave_runtime_tests")
            set_kind("binary")
            set_default(false)
            add_files("tests/main.cpp", "runtime/tests/*.cpp")
            add_deps("tau_runtime")
            add_packages("doctest")
            add_defines("DOCTEST_CONFIG_USE_STD_HEADERS")
            add_tests("default")
        target_end()
    end
end

target("tau_wave_vnet")
    set_kind("static")
    add_files("src/**.cpp")
    add_includedirs("include", {public = true})
    add_headerfiles("include/(tau/wave/vnet/**.hpp)")
    add_deps("tau_tun", {public = true})
target_end()

if has_config("tests") then
    target("tau_wave_vnet_tests")
        set_kind("binary")
        set_default(false)
        add_files("tests/**.cpp")
        add_includedirs("tests")
        add_deps("tau_wave_vnet")
        add_packages("doctest")
        add_defines("DOCTEST_CONFIG_USE_STD_HEADERS")
        add_tests("default")
    target_end()
end

-- The optional peer adapter consumes TIDE's datagrams. VNet itself needs only FIN.
if not has_config("gateway_only") then
    target("tau_wave_peer")
        set_kind("headeronly")
        add_includedirs("include", {public = true})
        add_headerfiles("include/(tau/wave/peer_path.hpp)")
        add_deps("tau_transfer_core", {public = true})
    target_end()
end

if os.scriptdir() == os.projectdir() then
    set_project("tauwave")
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
    option("tests", {default = true, showmenu = true, description = "Build unit tests"})
    if has_config("tests") then
        add_requires("doctest")
    end
    option("fin_dir", {default = "../tauFIN", showmenu = true, description = "Path to a tauFIN checkout"})
    includes(get_config("fin_dir"))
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
if os.scriptdir() ~= os.projectdir() then
    target("tau_wave_peer")
        set_kind("headeronly")
        add_includedirs("include", {public = true})
        add_headerfiles("include/(tau/wave/peer_path.hpp)")
        add_deps("tau_transfer_core", {public = true})
    target_end()
end

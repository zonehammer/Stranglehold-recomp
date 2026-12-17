# ---------------------------------------------------------------------------
# JwshPPC: the recompiled game code (generated/ppc), compiled as one static lib.
# ---------------------------------------------------------------------------
file(GLOB JWSH_PPC_SOURCES CONFIGURE_DEPENDS ${JWSH_GENERATED_DIR}/ppc_recomp.*.cpp)
add_library(JwshPPC STATIC ${JWSH_PPC_SOURCES} ${JWSH_GENERATED_DIR}/ppc_func_mapping.cpp)

target_include_directories(JwshPPC PUBLIC
    ${JWSH_GENERATED_DIR}
    ${XR_DIR}/thirdparty/simde
    ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Every generated file sees our hooks first (timebase, checked indirect calls).
set(JWSH_HOOKS_HEADER ${CMAKE_CURRENT_SOURCE_DIR}/include/jwsh_ppc_hooks.h)

if(MSVC) # clang-cl
    target_compile_options(JwshPPC PUBLIC /FI${JWSH_HOOKS_HEADER} -msse4.1)
    # Always optimise the generated code: unoptimised it uses enormous stack frames.
    target_compile_options(JwshPPC PRIVATE /W0 /O2 /clang:-fno-strict-aliasing)
else()
    target_compile_options(JwshPPC PUBLIC "SHELL:-include \"${JWSH_HOOKS_HEADER}\"" -msse4.1)
    target_compile_options(JwshPPC PRIVATE -w -O2 -fno-strict-aliasing)
endif()

# The 113k-line declarations header is included by all ~440 files.
target_precompile_headers(JwshPPC PRIVATE ${JWSH_GENERATED_DIR}/ppc_recomp_shared.h)

# ---------------------------------------------------------------------------
# StrangleholdRecomp: the host program
# ---------------------------------------------------------------------------
find_package(Python3 REQUIRED COMPONENTS Interpreter)
find_package(Threads REQUIRED)

file(GLOB_RECURSE JWSH_RUNTIME_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.h)
file(GLOB_RECURSE JWSH_KERNEL_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/kernel/*.cpp)

# Logging stubs for every import not implemented under src/kernel.
set(JWSH_STUBS_CPP ${CMAKE_CURRENT_BINARY_DIR}/import_stubs.cpp)
add_custom_command(
    OUTPUT ${JWSH_STUBS_CPP}
    COMMAND Python3::Interpreter ${JWSH_ROOT}/tools/gen_import_stubs.py
            ${JWSH_GENERATED_DIR}/ppc_recomp_shared.h
            ${CMAKE_CURRENT_SOURCE_DIR}/src/kernel
            ${JWSH_STUBS_CPP}
    DEPENDS ${JWSH_ROOT}/tools/gen_import_stubs.py ${JWSH_GENERATED_DIR}/ppc_recomp_shared.h ${JWSH_KERNEL_SOURCES}
    COMMENT "Generating import stubs")

# The renderer bridge is compiled with Xenia's settings (C++17, its include paths).
list(FILTER JWSH_RUNTIME_SOURCES EXCLUDE REGEX "/src/(gpu/xenia_bridge|apu/xenia_apu_bridge)\\.cpp$")
if(JWSH_RENDERER)
    add_library(FrRenderer STATIC ${CMAKE_CURRENT_SOURCE_DIR}/src/gpu/xenia_bridge.cpp
                            ${CMAKE_CURRENT_SOURCE_DIR}/src/apu/xenia_apu_bridge.cpp)
    xe_target(FrRenderer)
    target_include_directories(FrRenderer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src ${XE_TP}/stb ${JWSH_VERSION_INCLUDE})
    target_link_libraries(FrRenderer PUBLIC xe_gpu xe_apu)
    if(WIN32)
        target_link_libraries(FrRenderer PUBLIC xe_gpu_d3d12 dxguid)
        target_compile_definitions(FrRenderer PRIVATE JWSH_HAVE_D3D12=1)
    endif()
else()
    add_library(FrRenderer STATIC ${CMAKE_CURRENT_SOURCE_DIR}/renderer_stub/renderer_stub.cpp
                            ${CMAKE_CURRENT_SOURCE_DIR}/renderer_stub/apu_stub.cpp)
    target_include_directories(FrRenderer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
endif()

add_executable(StrangleholdRecomp ${JWSH_RUNTIME_SOURCES} ${JWSH_STUBS_CPP})
if(WIN32)
    # The game's icon (launcher/game.ico): the exe and its window (Xenia loads MAINICON).
    target_sources(StrangleholdRecomp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/strangleholdrecomp.rc)
    set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/strangleholdrecomp.rc PROPERTIES
                                OBJECT_DEPENDS "${CMAKE_SOURCE_DIR}/launcher/game.ico;${CMAKE_SOURCE_DIR}/launcher/versioninfo.rc")
endif()
# XenonUtils headers come via the XenonUtils link (after JwshPPC, so the generated
# ppc_context.h wins over the template of the same name).
target_include_directories(StrangleholdRecomp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src ${XR_DIR}/thirdparty/TinySHA1 ${JWSH_VERSION_INCLUDE})
target_link_libraries(StrangleholdRecomp PRIVATE JwshPPC FrRenderer XenonUtils Threads::Threads)
if(JWSH_HAVE_SDL)
    target_link_libraries(StrangleholdRecomp PRIVATE SDL2::SDL2-static)
    target_compile_definitions(StrangleholdRecomp PRIVATE JWSH_HAVE_SDL=1)
endif()

if(WIN32)
    target_compile_definitions(StrangleholdRecomp PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS)
    if(MINGW)
        target_link_libraries(StrangleholdRecomp PRIVATE xinput1_4 winmm dxgi mfplat mfreadwrite mfuuid ole32)
        # Guest code recurses deeply; give the main thread a big stack too.
        # The map file lets tools/resolve_profile.py name profiled addresses.
        target_link_options(StrangleholdRecomp PRIVATE -Wl,--stack,16777216 -Wl,-Map=$<TARGET_FILE_DIR:StrangleholdRecomp>/StrangleholdRecomp.map)
        # A windowed app (no console window); main() stays the entry point.
        target_link_options(StrangleholdRecomp PRIVATE -Wl,--subsystem,windows)
        # Release builds drop the symbol/debug sections (the .map above keeps the names for
        # tools/resolve_profile.py); smaller exe, fewer antivirus false positives.
        target_link_options(StrangleholdRecomp PRIVATE $<$<CONFIG:Release>:-s>)
    else()
        target_link_libraries(StrangleholdRecomp PRIVATE xinput winmm dxgi mfplat mfreadwrite mfuuid ole32)
        target_link_options(StrangleholdRecomp PRIVATE /MAP:$<TARGET_FILE_DIR:StrangleholdRecomp>/StrangleholdRecomp.map /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup)
    endif()
endif()
if(MSVC)
    target_compile_options(StrangleholdRecomp PRIVATE /clang:-fno-strict-aliasing -Wno-unused-parameter)
    # Guest code recurses deeply; give the main thread a big stack too.
    target_link_options(StrangleholdRecomp PRIVATE /STACK:16777216)
else()
    target_compile_options(StrangleholdRecomp PRIVATE -fno-strict-aliasing -Wall -Wno-unused-parameter -Wno-unused-function)
endif()

# HD replacements for the game's button icons (assets/hd_textures, see prompts.cpp).
if(EXISTS ${CMAKE_SOURCE_DIR}/assets/hd_textures)
    add_custom_command(TARGET StrangleholdRecomp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets/hd_textures
                $<TARGET_FILE_DIR:StrangleholdRecomp>/hd_textures)
endif()

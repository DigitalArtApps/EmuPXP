set(ARMIPS_REGEXP OFF CACHE BOOL "" FORCE)
set(ARMIPS_LIBRARY_ONLY ON CACHE BOOL "" FORCE)
if(WIN32 OR USE_LIBNX)
	# ghc::filesystem doesn't know the Switch.
	set(ARMIPS_USE_STD_FILESYSTEM ON CACHE BOOL "" FORCE)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/armips/CMakeLists.txt")
	add_subdirectory(armips)
endif()

if(NOT USING_GLES2 AND NOT NO_OPENGL)
	if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/glew/CMakeLists.txt")
		add_subdirectory(glew)
	endif()
endif()

set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "let's not build binaries we don't need" FORCE)
set(SPIRV_CROSS_EXCEPTIONS_TO_ASSERTIONS ON CACHE BOOL "let's not use exceptions" FORCE)
set(ENABLE_SPVREMAPPER OFF CACHE BOOL "we don't need spvremapper" FORCE)

set(ZLIB_BUILD_EXAMPLES OFF CACHE BOOL "we don't need zlib examples" FORCE)

if(NOT WIN32)
	set(ENABLE_HLSL OFF CACHE BOOL "let's not build HLSL support we don't need" FORCE)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cmake/cpu_features/CpuFeaturesConfig.cmake.in")
	add_subdirectory(cmake/cpu_features EXCLUDE_FROM_ALL)
endif()

if(ANDROID)
	set(ENABLE_PCH OFF CACHE BOOL "" FORCE)
endif()

set(SKIP_GLSLANG_INSTALL ON CACHE BOOL "" FORCE)
set(ENABLE_GLSLANG_INSTALL OFF)

if (USE_LIBNX)
	set(UNIX ON CACHE BOOL "" FORCE)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/glslang/CMakeLists.txt")
	add_subdirectory(glslang EXCLUDE_FROM_ALL)
endif()
if (USE_LIBNX)
	unset(UNIX CACHE)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/snappy/snappy.cpp")
	add_subdirectory(snappy)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/lua/lapi.c")
	add_subdirectory(lua-build)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/at3_standalone/CMakeLists.txt")
	add_subdirectory(at3_standalone)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/udis86/CMakeLists.txt")
	add_subdirectory(udis86)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/SPIRV-Cross/spirv_glsl.cpp")
	add_subdirectory(SPIRV-Cross-build)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/rcheevos/src/api/rc_api_common.c")
	add_subdirectory(rcheevos-build)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/gason/CMakeLists.txt")
	add_subdirectory(gason)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/vma/CMakeLists.txt")
	add_subdirectory(vma)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cityhash/CMakeLists.txt")
	add_subdirectory(cityhash)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/lzma-sdk/CMakeLists.txt")
	add_subdirectory(lzma-sdk)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/basis_universal/CMakeLists.txt")
	add_subdirectory(basis_universal)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/pugixml/CMakeLists.txt")
	add_subdirectory(pugixml)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/libkirk/CMakeLists.txt")
	add_subdirectory(libkirk)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/sfmt19937/CMakeLists.txt")
	add_subdirectory(sfmt19937)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/xbrz/CMakeLists.txt")
	add_subdirectory(xbrz)
endif()

add_library(xxhash STATIC
	xxhash.c
	xxhash.h
)

# Only the deflate encoder, for writing CSO files (Core/FileSystems/CSOCompress.cpp).
add_library(libdeflate STATIC
	libdeflate/lib/deflate_compress.c
	libdeflate/lib/utils.c
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/aemu_postoffice/client/postoffice.c")
	set(aemu_postoffice_client_obj
		aemu_postoffice/client/postoffice.c
		aemu_postoffice/client/postoffice_mem_stdc.c
		aemu_postoffice/client/mutex_impl_cpp.cpp
		aemu_postoffice/client/delay_impl_cpp.cpp
		aemu_postoffice/client/log_impl_ppsspp.cpp
		aemu_postoffice/client/list.c
		aemu_postoffice/client/enet.c
		aemu_postoffice/adhocctl/client/adhocctl.c
		aemu_postoffice/adhocctl/client/adhocctl_mem.c
	)

	if(WIN32)
		list(APPEND aemu_postoffice_client_obj
			aemu_postoffice/client/sock_impl_windows.c
		)
	endif()

	if(LINUX OR ANDROID OR MACOSX OR IOS OR BSD OR USE_LIBNX)
		list(APPEND aemu_postoffice_client_obj
			aemu_postoffice/client/sock_impl_linux.c
		)
	endif()

	add_library(aemu_postoffice_client STATIC
		${aemu_postoffice_client_obj}
	)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/aemu_postoffice/server_cpp/server.cpp")
	set(aemu_postoffice_server_obj
		aemu_postoffice/server_cpp/server.cpp
		aemu_postoffice/server_cpp/session.cpp
		aemu_postoffice/server_cpp/semaphore.cpp
		aemu_postoffice/server_cpp/log.cpp
		aemu_postoffice/server_cpp/common.cpp
		aemu_postoffice/server_cpp/enet.cpp
		aemu_postoffice/server_cpp/snapshot.cpp
	)

	if(WIN32)
		list(APPEND aemu_postoffice_server_obj
			aemu_postoffice/server_cpp/native_socket_windows.cpp
		)
	endif()

	if(LINUX OR ANDROID OR MACOSX OR IOS OR BSD OR USE_LIBNX)
		list(APPEND aemu_postoffice_server_obj
			aemu_postoffice/server_cpp/native_socket_linux.cpp
		)
	endif()

	add_library(aemu_postoffice_server STATIC
		${aemu_postoffice_server_obj}
	)
endif()

set(FT_REQUIRE_ZLIB OFF CACHE BOOL "" FORCE)
set(FT_REQUIRE_BZIP2 OFF CACHE BOOL "" FORCE)
set(FT_REQUIRE_PNG OFF CACHE BOOL "" FORCE)
set(FT_REQUIRE_HARFBUZZ OFF CACHE BOOL "" FORCE)
set(FT_REQUIRE_BROTLI OFF CACHE BOOL "" FORCE)

if(ATLAS_TOOL AND NOT USE_SYSTEM_FREETYPE)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/freetype/CMakeLists.txt")
        add_subdirectory(freetype freetype-build)
    endif()
endif()

if(NOT LIBRETRO)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/imgui/CMakeLists.txt")
        add_subdirectory(imgui)
    endif()
endif()

if(NOT HTTPS_NOT_AVAILABLE)
	if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/naett-lib/src/naett_core.c")
		add_subdirectory(naett-build)
	endif()
endif()

if(USE_DISCORD AND NOT IOS AND NOT LIBRETRO)
	if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/discord-rpc/CMakeLists.txt")
		add_subdirectory(discord-rpc-build)
	endif()
endif()

if(NOT USE_SYSTEM_LIBCHDR)
	if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/libchdr/deps/lzma-26.02/src/LzmaDec.c" OR EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/libchdr/src/libchdr_chd.c")
		add_subdirectory(libchdr-build)
	endif()
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/zstd/lib/common/debug.c")
	add_subdirectory(zstd-build)
endif()

if(BUILD_BUNDLED_FFMPEG)
	add_subdirectory(ffmpeg-build)
endif()

if(ANDROID)
    if (ARM64)
        if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/libadrenotools/CMakeLists.txt")
            add_subdirectory(libadrenotools)
        endif()
    endif()
endif()

foreach(lib_name armips glslang OGLCompiler OSDependent SPIRV spirv-cross-glsl lua rcheevos aemu_postoffice_client aemu_postoffice_server naett chdr SPVRemapper spirv-cross-hlsl spirv-cross-msl)
	if(NOT TARGET ${lib_name})
		add_library(${lib_name} INTERFACE)
	endif()
endforeach()

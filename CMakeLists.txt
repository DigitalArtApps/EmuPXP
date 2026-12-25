cmake_minimum_required(VERSION 3.18.1)
project("nativeBridge")

# Configuración del estándar C++17 y optimización de rendimiento
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(
    -O3
    -ftree-vectorize
    -fomit-frame-pointer
    -fdata-sections
    -ffunction-sections
    -DNDEBUG
)

set(PPSSPP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/emupxp")

# Variables forzadas para compilar el núcleo PPSSPP en modo Libretro sin GUI
set(LIBRETRO ON CACHE BOOL "" FORCE)
set(ANDROID ON CACHE BOOL "" FORCE)
set(USING_GLES2 ON CACHE BOOL "" FORCE)
set(VULKAN OFF CACHE BOOL "" FORCE)
set(OPENXR OFF CACHE BOOL "" FORCE)
set(USE_FFMPEG ON CACHE BOOL "" FORCE)
set(UNITTEST OFF CACHE BOOL "" FORCE)
set(HEADLESS OFF CACHE BOOL "" FORCE)
set(USE_CCACHE OFF CACHE BOOL "" FORCE)
set(USE_SYSTEM_LIBPNG OFF CACHE BOOL "" FORCE)
set(USE_SYSTEM_ZSTD OFF CACHE BOOL "" FORCE)
set(USE_SYSTEM_SNAPPY OFF CACHE BOOL "" FORCE)
set(USE_SYSTEM_LIBZIP OFF CACHE BOOL "" FORCE)
set(USE_SYSTEM_LIBCURL OFF CACHE BOOL "" FORCE)
set(USE_SYSTEM_MINIUPNPC OFF CACHE BOOL "" FORCE)
set(USE_MINIUPNPC OFF CACHE BOOL "" FORCE)
set(USE_DISCORD OFF CACHE BOOL "" FORCE)

# Subdirectorio del núcleo emupxp (PPSSPP)
add_subdirectory(emupxp)

# Inclusión de cabeceras necesarias
include_directories(
    ${PPSSPP_DIR}
    ${PPSSPP_DIR}/libretro
    ${PPSSPP_DIR}/libretro/libretro-common/include
    ${PPSSPP_DIR}/Common
    ${PPSSPP_DIR}/Core
    ${PPSSPP_DIR}/GPU
)

# Definición de la librería puente JNI
add_library(
    nativeBridge
    SHARED
    nativeBridge.cpp
)

# Enlace con ppsspp_libretro y las librerías del sistema NDK
target_link_libraries(
    nativeBridge
    PRIVATE
    ppsspp_libretro
    android
    log
    EGL
    GLESv2
    OpenSLES
    z
)

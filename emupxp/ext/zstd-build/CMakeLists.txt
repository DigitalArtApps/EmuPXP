cmake_minimum_required (VERSION 3.13.0)
project (libzstd_static C)

set(SRC_DIR ../zstd/lib)

file(GLOB_RECURSE ZSTD_SOURCES "${SRC_DIR}/*.c")

if(ZSTD_SOURCES)
    add_library(libzstd_static STATIC ${ZSTD_SOURCES})
else()
    add_library(libzstd_static STATIC ${SRC_DIR}/zstd_stub.c)
endif()

target_include_directories(libzstd_static PUBLIC ${SRC_DIR})

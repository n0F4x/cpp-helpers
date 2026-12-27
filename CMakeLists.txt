cmake_minimum_required(VERSION 4.5)

include(CheckCXXSymbolExists)

project(cpp-helpers-dev)

set(project_prefix NFH_)

option(${project_prefix}ENABLE_TESTS "Enables building tests" OFF)


# We only support Clang for now
if (${CMAKE_CXX_COMPILER_ID} STREQUAL "Clang")
    check_cxx_symbol_exists(_LIBCPP_VERSION "vector" LIBCPP)

    add_compile_options(
            -Werror
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wno-missing-field-initializers
            -Wnon-virtual-dtor
            -Wold-style-cast
            -Wcast-align
            -Wcast-qual
            -Wnrvo
            -Wimplicit-fallthrough
            -Wno-unused-command-line-argument
    )
endif ()


add_subdirectory(lib)

if (${project_prefix}ENABLE_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif ()


if (DEFINED CMAKE_TOOLCHAIN_FILE)
    # This message is here to mitigate the "CMAKE_TOOLCHAIN_FILE not used warning"
    message(STATUS "Using toolchain file: ${CMAKE_TOOLCHAIN_FILE}")
endif ()

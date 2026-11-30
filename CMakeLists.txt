#
# Copyright (C) 2025  Tetex7
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.
#

cmake_minimum_required(VERSION 3.16)


if(NOT DEFINED TGVM_CONFIG_VERSION)
    set(TGVM_CONFIG_VERSION 0.0.0)
endif()

project(libtgvm VERSION ${TGVM_CONFIG_VERSION} LANGUAGES C CXX)

include(BuildOptions.cmake)

# Set output directory
set(BIN_DIR ${CMAKE_BINARY_DIR}/build)
set(ARCHIVE_OUTPUT_DIRECTORY "${BIN_DIR}")
set(LIBRARY_OUTPUT_DIRECTORY "${BIN_DIR}")
set(RUNTIME_OUTPUT_DIRECTORY "${BIN_DIR}")

# Compiler flags
if (TGVM_CONFIG_DEBUG)
    set(DEBUG_FLAGS -O0)
else()
    set(DEBUG_FLAGS -O1)
endif()

if(TGVM_CONFIG_ENABLE_STACK_TRACE)
    if (WIN32)
        message(WARNING "If you are cross compiling on Linux please set PKG_CONFIG_EXECUTABLE to a Cross compiler wrapper")
    endif ()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(BACKTRACE REQUIRED libbacktrace)
    message(STATUS "Stacktrace component enabled")
    message(STATUS "Using backtrace for stacktrace")
    include_directories(${BACKTRACE_INCLUDES})
    link_libraries(${BACKTRACE_LIBRARIES})
endif ()

include(base_interface.cmake)

configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/tgvm_config.h.in
        ${CMAKE_CURRENT_SOURCE_DIR}/include/libtgvm/tgvm_config.h
)
include_directories(include)
add_subdirectory(libtgvm)
add_subdirectory(rttest)
add_subdirectory(tgasm)

#if (NOT TGVM_CONFIG_NO_TESTING_SUITE)
#    message(STATUS "Loading Gtesting Component")
#    find_package(GTest REQUIRED)
#    enable_testing()
#    add_subdirectory(Testing)
#else ()
#    message(STATUS "gTesting suite disabled")
#endif ()

#if (TGVM_USE_CPACK_PACKAGING)
#    message(STATUS "Loading Cpack Component")
#    include(Packaging.cmake)
#else ()
#    message(STATUS "Cpack Component disabled")
#    set(CMAKE_SKIP_INSTALL_RULES ON)
#    message(STATUS "Disabling Shared object versioning Suffix")
#    set(CMAKE_PLATFORM_NO_VERSIONED_SONAME  ON)
#endif ()
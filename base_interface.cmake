#
# Copyright (C) 2024  Tetex7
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
include_guard(GLOBAL)

add_library(base_interface INTERFACE)
target_compile_features(base_interface INTERFACE
        c_std_99
#        cxx_std_26
)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

target_compile_options(base_interface INTERFACE ${DEBUG_FLAGS} -g -Wall -Werror -fno-strict-aliasing -fvisibility=hidden -Wno-unused-parameter -Wno-unused-variable -Wno-unused-function)
target_compile_options(base_interface INTERFACE $<$<COMPILE_LANGUAGE:C>:-std=c99>)
target_compile_options(base_interface INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-std=c++26>)
target_include_directories(base_interface INTERFACE ${CMAKE_CURRENT_BINARY_DIR}/include)
#include_directories(${CMAKE_CURRENT_BINARY_DIR}/include)

if (CMAKE_C_COMPILER_ID MATCHES "Clang")
    message(STATUS "Disabling clang specific warnings")
else ()
    target_compile_options(base_interface INTERFACE -Wno-multistatement-macros)
    target_compile_options(base_interface INTERFACE $<$<COMPILE_LANGUAGE:CXX>:-freflection>)
endif ()
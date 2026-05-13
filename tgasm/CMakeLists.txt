#
# Copyright (C) 2026  Tetex7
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
if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()


file(GLOB TGASM_C_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.c")
file(GLOB TGASM_CPP_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.cpp")

add_executable(tgasm ${TGASM_CPP_SOURCES})
target_link_libraries(tgasm PUBLIC tgvm)
target_link_libraries(tgasm PUBLIC base_interface)

find_package(Boost REQUIRED COMPONENTS program_options process)
target_link_libraries(tgasm PRIVATE Boost::program_options)
target_link_libraries(tgasm PRIVATE Boost::process)

set_target_output(tgasm ${BIN_DIR})
target_include_directories(tgasm PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
set_target_output(tgasm ${BIN_DIR})

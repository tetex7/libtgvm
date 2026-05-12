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
file(GLOB TGVM_C_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c" "${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.c")
file(GLOB TGVM_CPP_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.cpp")

if (TGVM_CONFIG_STATIC_ONLY)
    add_library(tgvm STATIC ${TGVM_C_SOURCES} ${TGVM_CPP_SOURCES})
else ()
    add_library(tgvm SHARED ${TGVM_C_SOURCES} ${TGVM_CPP_SOURCES})
endif ()
target_link_libraries(tgvm PRIVATE base_interface)
target_compile_definitions(tgvm PRIVATE BUILDING_TGVM)
target_include_directories(tgvm PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
set_target_output(tgvm ${BIN_DIR})
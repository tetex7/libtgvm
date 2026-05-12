/*
 * Copyright (C) 2025  Tetex7
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

//
// Created by tete on 12/09/2025.
//

#include <libtgvm/vm_registers.hpp>
#include <stdexcept>
#include <cstring>

namespace libtgvm::vm
{
    core_registers_t laodRegisterStateFromBuff(const std::array<byte_t, sizeof(core_registers_t)>& buff)
    {
        core_registers_t vm{};
        std::memcpy(&vm, buff.data(), sizeof(core_registers_t));
        return vm;
    }

    std::array<byte_t, sizeof(core_registers_t)> storeRegisterStateToBuff(const core_registers_t& registers)
    {
        std::array<byte_t, sizeof(core_registers_t)> out = {0};
        std::memcpy(out.data(), &registers, sizeof(core_registers_t));
        return out;
    }

    bool opcode_description_t::operator==(const opcode_description_t& b) const
    {
        return this->opcode == b.opcode && this->prefix == b.prefix;
    }

    bool opcode_description_t::operator<(const opcode_description_t& b) const
    {
        if (opcode != b.opcode)
            return opcode < b.opcode;

        return prefix < b.prefix;
    }

    bool instruction_opcode_description_t::operator==(const instruction_opcode_description_t& b) const
    {
        return this->opcode == b.opcode &&
               this->register_modified0 == b.register_modified0 &&
               this->register_modified1 == b.register_modified1 &&
               this->register_modified2 == b.register_modified2 &&
               this->register_modified3 == b.register_modified3;
    }

    bool instruction_opcode_description_t::operator<(const instruction_opcode_description_t& b) const
    {
        return this->opcode < b.opcode;
    }
}

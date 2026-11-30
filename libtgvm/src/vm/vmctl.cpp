/*
 * Copyright (C) 2026  Tetex7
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
// Created by tete on 05/09/2026.
//

#include <functional>
#include <map>
#include <print>
#include <libtgvm/vm_registers.hpp>
#include <libtgvm/vm/VirtualProcessor.hpp>



namespace libtgvm::vm
{
    working_word_t get_reg_value(VirtualProcessor& processor, VirtualCore& core, processor_register_opcode_mods reg, working_word_t imm);
    void set_reg_value(VirtualProcessor& processor, VirtualCore& core, processor_register_opcode_mods reg, working_word_t val);

    static bool vmctl_new_core(VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction)
    {
        virtual_address_t ptr = thisCore.getCoreRegisters().a0;

        thisCore.getCoreRegisters().rt0 = processor.mkNewCore(ptr).getCoreRegisters().cev;
        return true;
    }

    static bool vmctl_print(VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction)
    {
        virtual_address_t strPtr = thisCore.getCoreRegisters().a0;
        working_word_t strLen = thisCore.getCoreRegisters().a1;

        if (strLen == 0)
        {
            thisCore.vmInterrupt(
                processor.getGlobalRegisters().ihp,
                ProcessorFaults::VMCTL_ERROR,
                strPtr,
                strLen
            );
            return true;
        }

        std::vector<byte_t> string = std::vector<byte_t>(strLen);


        for (working_word_t i = 0; i < strLen; i++)
        {
             string[i] = processor.getVirtualMemoryController().readByteAtAddress(strPtr + i);
        }

        string.push_back(0);

        std::string ss = std::string(string.begin(), string.end());

        std::println("{}",ss);



        thisCore.getCoreRegisters().rt0 = ss.size();
        //std::println("{} {}",ss.size(), static_cast<register_t>(thisCore.getCoreRegisters().rt0));
        return true;
    }

    static bool vmctl_reg_print(VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction)
    {
        working_word_t reg = thisCore.getCoreRegisters().a0;

        std::string ss = std::format("{0}", reg);

        std::println("{}",ss);



        thisCore.getCoreRegisters().rt0 = ss.size();
        //std::println("{} {}",ss.size(), static_cast<register_t>(thisCore.getCoreRegisters().rt0));
        return true;
    }


    enum class VmctlNub : working_word_t
    {
        PRINT,
        PRINT_REG
    };

    bool vmctl_inst(VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction)
    {
        const register_t call_nub = thisCore.getCoreRegisters().sys;
        switch (static_cast<VmctlNub>(call_nub))
        {
        case VmctlNub::PRINT:
                return vmctl_print(processor, thisCore, instruction);
        case VmctlNub::PRINT_REG:
                return vmctl_reg_print(processor, thisCore, instruction);
        default:
                break;
        }
        return false;
    }
}
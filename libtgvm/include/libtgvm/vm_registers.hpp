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

#ifndef TGVM_VM_REGISTERS_HPP
#define TGVM_VM_REGISTERS_HPP
#include <array>
//#include <format>
#include <functional>
#include <string>
#include <libtgvm/types.hpp>

namespace libtgvm::vm
{

    namespace cpu_flags
    {
        constexpr flag8b_t Z = 1 << 0;  // Zero flag
        constexpr flag8b_t N = 1 << 1;  // Negative flag
        constexpr flag8b_t C = 1 << 2;  // Carry flag
        constexpr flag8b_t V = 1 << 3;  // Overflow flag
        constexpr flag8b_t I = 1 << 4;  // Interrupt enable
    }

    namespace privilege_flags
    {
        constexpr flag8b_t P = 1 << 0; // Privilege mode (Intel would have 3 rings we have 2 kernel and user
        constexpr flag8b_t I = 1 << 1; // Set if interrupt calling instructions should be privileged
        constexpr flag8b_t S = 1 << 2; // Sets if syscalls instructions should be privileged
        constexpr flag8b_t J = 1 << 3; // Sets if any instruction changing the instruction pointer should be privileged(Only use this when you're really paranoid)
        constexpr flag8b_t N = 1 << 4; // Allows non-executable stack(Uses primitive checks to see if the IP is not within the bounds of the stack)
    }

    //Registers scoped to a core(Thread)
    struct TGVM_PUB_API_OPEN core_registers_t
    {
        virtual_address_t cev;   // Cores entry vector(For the main core cev is 0x00000) This is immutable
        virtual_address_t ip;    // Instruction pointer aka program counter
        virtual_address_t sbp;   // Stack Base pointer
        virtual_address_t sep;   // Stack end pointer
        virtual_address_t sidxp; // The current stack index


        //These MIPS style registers are for (functions/subroutines/syscall/interrupt)
        //a C ABI should use these for arguments and returns more than four arguments put it on the stack
        //Same goes for interrupt or syscall handlers

        //So many return registers for languages that have multi return
        union TGVM_NO_IMPLICIT_PADDING
        {
            struct TGVM_NO_IMPLICIT_PADDING
            {
                register_t rt0; // MIPS style return Register0
                register_t rt1; // MIPS style return Register1
                register_t rt2; // MIPS style return Register2
                register_t rt3; // MIPS style return Register3
                register_t rt4; // MIPS style return Register4
                register_t rt5; // MIPS style return Register5
            };
            //We might as well use modern C++ arrays they're the same in RAM
            std::array<register_t, 6> rt_registers;  // Array index general return registers
        };

        union TGVM_NO_IMPLICIT_PADDING
        {
            struct TGVM_NO_IMPLICIT_PADDING
            {
                register_t a0; // MIPS style Argument Register0
                register_t a1; // MIPS style Argument Register1
                register_t a2; // MIPS style Argument Register2
                register_t a3; // MIPS style Argument Register3
                register_t a4; // MIPS style Argument Register4
                register_t a5; // MIPS style Argument Register5
            };
            std::array<register_t, 6> aregisters;  // Array index general Argument registers
        };
        //End of MIPS style registers

        union TGVM_NO_IMPLICIT_PADDING
        {
            struct TGVM_NO_IMPLICIT_PADDING
            {
                register_t r0;         // General purpose register0
                register_t r1;         // General purpose register1
                register_t r2;         // General purpose register2
                register_t r3;         // General purpose register3
                register_t r4;         // General purpose register4
                register_t r5;         // General purpose register5
                register_t r6;         // General purpose register6
                register_t r7;         // General purpose register7
                register_t r8;         // General purpose register8
                register_t r9;         // General purpose register9
                register_t r10;        // General purpose register10
                register_t r11;        // General purpose register11
                register_t r12;        // General purpose register12
                register_t r13;        // General purpose register13
                register_t r14;        // General purpose register14
            };
            std::array<register_t, 16> gregisters;  // Array index general purpose registers
        };

        register_t sys;        // A Register for syscall/interrupt numbers
        flag8b_t cpu_flags;        // Processor flags

        //Pulled from a hidden Per core return stack (A luxury of virtualization)
        virtual_address_t lr;  // linker register for arm-style return

        lev_t lev;             // Last error value(Used by software)
        lev_t hlev;            // Last hardware error value Usually leading into an interrupt being triggered(like div by zero)

        cid_t core_id;         // core id(Usually the runtime TID)

        byte_t rb1;            // nes style classic random numbers (Incremented every so often)

        // Any Opcode using this should be privileged
        flag8b_t privilege_flags; // Privilege flags (Kernel stuff)


        inline void setCpuFlag(flag8b_t flag) { cpu_flags |= flag; }
        inline void clearCpuFlag(flag8b_t flag) { cpu_flags &= ~flag; }
        inline bool isCpuFlagSet(flag8b_t flag) const { return cpu_flags & flag; }

        inline void setPrivilegeFlag(flag8b_t flag) { privilege_flags |= flag; }
        inline void clearPrivilegeFlag(flag8b_t flag) { privilege_flags &= ~flag; }
        inline bool isPrivilegeFlagSet(flag8b_t flag) const { return privilege_flags & flag; }
    };

    //Global registers for the processor
    struct processor_registers_t
    {
        virtual_address_t ihp;   // Interrupt handler pointer (Use for errors and general purpose Interrupts)
        virtual_address_t schp;  // Syscall handler pointer
        virtual_address_t klim;  // Kernel protected space length
        // ihp and schp Registers all op codes around moving or moving out values from these Should be privileged
    };


    core_registers_t laodRegisterStateFromBuff(const std::array<byte_t, sizeof(core_registers_t)>& buff);
    std::array<byte_t, sizeof(core_registers_t)> storeRegisterStateToBuff(const core_registers_t& registers);

    enum class processor_register_opcode_mods : std::uint8_t
    {
        //General purpose registers
        R0 = 0,
        R1,
        R2,
        R3,
        R4,
        R5,
        R6,
        R7,
        R8,
        R9,
        R10,
        R11,
        R12,
        R13,
        R14,

        //Return registers
        RT0 = 20,
        RT1,
        RT2,
        RT3,
        RT4,
        RT5,

        //Argument registers
        A0 = 30,
        A1,
        A2,
        A3,
        A4,
        A5,

        //Very important registers
        IP = 50,
        SBP,
        SEP,
        SIDXP,
        SYS,
        CPU_FLAGS,
        LR,
        LEV,

        //Always privileged registers
        SCHP = 100,
        IHP,
        KLIM,
        PRIVILEGE_FLAGS,

        //Special immutable registers
        CEV = 200,
        CORE_ID,
        HLEV,
        RB1,
        IMM,
        NO_REG = UINT8_MAX
    };

    struct TGVM_NO_IMPLICIT_PADDING TGVM_PUB_API_OPEN opcode_description_t
    {
        byte_t prefix;
        std::uint16_t opcode;
        bool operator==(const opcode_description_t& b) const;
        bool operator<(const opcode_description_t& b) const;
    };

    struct TGVM_NO_IMPLICIT_PADDING TGVM_PUB_API_OPEN instruction_opcode_description_t
    {
        opcode_description_t opcode;
        processor_register_opcode_mods register_modified0;
        processor_register_opcode_mods register_modified1;
        processor_register_opcode_mods register_modified2;
        processor_register_opcode_mods register_modified3;
        bool operator==(const instruction_opcode_description_t& b) const;
        bool operator<(const instruction_opcode_description_t& b) const;
    };



    struct TGVM_NO_IMPLICIT_PADDING TGVM_PUB_API_OPEN processor_instruction_t
    {
        instruction_opcode_description_t desc;
        working_word_t immediate0;
        working_word_t immediate1;
    };
}

template<>
struct std::hash<libtgvm::vm::opcode_description_t>
{
    std::size_t operator()(const libtgvm::vm::opcode_description_t& v) const noexcept
    {
        std::size_t h = 0;

        auto hash_combine = [&h](std::size_t x)
        {
            // boost-style hash combine
            h ^= x + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        };

        hash_combine(std::hash<libtgvm::byte_t>{}(v.prefix));
        hash_combine(std::hash<std::uint16_t>{}(v.opcode));


        return h;
    }
};

template<>
struct std::hash<libtgvm::vm::instruction_opcode_description_t>
{
    std::size_t operator()(const libtgvm::vm::instruction_opcode_description_t& v) const noexcept
    {
        std::size_t h = 0;

        auto hash_combine = [&h](std::size_t x)
        {
            // boost-style hash combine
            h ^= x + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        };

        hash_combine(std::hash<libtgvm::vm::opcode_description_t>{}(v.opcode));
        hash_combine(std::hash<std::uint8_t>{}(static_cast<std::uint8_t>(v.register_modified0)));
        hash_combine(std::hash<std::uint8_t>{}(static_cast<std::uint8_t>(v.register_modified1)));
        hash_combine(std::hash<std::uint8_t>{}(static_cast<std::uint8_t>(v.register_modified2)));
        hash_combine(std::hash<std::uint8_t>{}(static_cast<std::uint8_t>(v.register_modified3)));

        return h;
    }
};

/*#include <sstream>

struct std::formatter<tgvm::vm::core_registers_t> : std::formatter<std::string> {
    auto format(const tgvm::vm::core_registers_t& registers, std::format_context& ctx) const {
        std::stringstream strs;

        std::println(strs, "cev=0x{:X}", registers.cev);
        std::println(strs, "ip=0x{:X}", registers.ip);
        std::println(strs, "sbp=0x{:X}", registers.sbp);
        std::println(strs, "sep=0x{:X}", registers.sep);
        std::println(strs, "sidxp=0x{:X}", registers.sidxp);
        std::println(strs, "");


        for (std::size_t i = 0; i < 6; i++)
        {
            std::println(strs, "rt{}=0x{:X}", i, registers.rt_registers[i]);
        }

        std::println(strs, "");

        for (std::size_t i = 0; i < 6; i++)
        {
            std::println(strs, "a{}=0x{:X}", i, registers.aregisters[i]);
        }

        std::println(strs, "");

        for (std::size_t i = 0; i < 15; i++)
        {
            std::println(strs, "r{}=0x{:X}", i, registers.gregisters[i]);
        }

        std::println(strs, "");
        std::println(strs, "sys=0x{:X}", registers.sys);
        std::println(strs, "cpu_flags=0x{:X}", registers.cpu_flags);
        std::println(strs, "lr=0x{:X}", registers.lr);

        return std::formatter<std::string>::format(
            strs.str(),
            ctx
        );
    }
};*/
#endif //VM_REGISTERS_HPP

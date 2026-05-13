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
// Created by tete on 12/12/2025.
//
#include <functional>
#include <map>
#include <print>
#include <libtgvm/vm_registers.hpp>

#include "libtgvm/vm/VirtualProcessor.hpp"


namespace libtgvm::vm
{
    bool vmctl_inst(VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction);

    working_word_t get_reg_value(VirtualProcessor& processor, VirtualCore& core, processor_register_opcode_mods reg, working_word_t imm)
    {
        if (reg == processor_register_opcode_mods::IMM)
            return imm;

        auto& regs = core.getCoreRegisters();

        if (reg >= processor_register_opcode_mods::R0 && reg <= processor_register_opcode_mods::R14)
            return regs.gregisters[static_cast<std::size_t>(reg) - static_cast<std::size_t>(processor_register_opcode_mods::R0)];
        if (reg >= processor_register_opcode_mods::A0 && reg <= processor_register_opcode_mods::A5)
            return regs.aregisters[static_cast<std::size_t>(reg) - static_cast<std::size_t>(processor_register_opcode_mods::A0)];
        if (reg >= processor_register_opcode_mods::RT0 && reg <= processor_register_opcode_mods::RT5)
            return regs.rt_registers[static_cast<std::size_t>(reg) - static_cast<std::size_t>(processor_register_opcode_mods::RT0)];

        switch (reg)
        {
            case processor_register_opcode_mods::IP: return regs.ip;
            case processor_register_opcode_mods::SBP: return regs.sbp;
            case processor_register_opcode_mods::SEP: return regs.sep;
            case processor_register_opcode_mods::SIDXP: return regs.sidxp;
            case processor_register_opcode_mods::SYS: return regs.sys;
            case processor_register_opcode_mods::CPU_FLAGS: return regs.cpu_flags;
            case processor_register_opcode_mods::LR: return regs.lr;
            case processor_register_opcode_mods::LEV: return regs.lev;
            case processor_register_opcode_mods::CEV: return regs.cev;
            case processor_register_opcode_mods::CORE_ID: return regs.core_id;
            case processor_register_opcode_mods::HLEV: return regs.hlev;
            case processor_register_opcode_mods::RB1: return regs.rb1;
            case processor_register_opcode_mods::SCHP: return processor.getGlobalRegisters().schp;
            case processor_register_opcode_mods::IHP: return processor.getGlobalRegisters().ihp;
            case processor_register_opcode_mods::KLIM: return processor.getGlobalRegisters().klim;
            case processor_register_opcode_mods::PRIVILEGE_FLAGS: return regs.privilege_flags;
            default: return 0;
        }
    }

    void set_reg_value(VirtualProcessor& processor, VirtualCore& core, processor_register_opcode_mods reg, working_word_t val)
    {
        auto& regs = core.getCoreRegisters();

        if (reg >= processor_register_opcode_mods::R0 && reg <= processor_register_opcode_mods::R14)
            regs.gregisters[static_cast<std::size_t>(reg) - static_cast<std::size_t>(processor_register_opcode_mods::R0)] = val;
        else if (reg >= processor_register_opcode_mods::A0 && reg <= processor_register_opcode_mods::A5)
            regs.aregisters[static_cast<std::size_t>(reg) - static_cast<std::size_t>(processor_register_opcode_mods::A0)] = val;
        else if (reg >= processor_register_opcode_mods::RT0 && reg <= processor_register_opcode_mods::RT5)
            regs.rt_registers[static_cast<std::size_t>(reg) - static_cast<std::size_t>(processor_register_opcode_mods::RT0)] = val;
        else
        {
            switch (reg)
            {
                case processor_register_opcode_mods::IP: regs.ip = val; break;
                case processor_register_opcode_mods::SBP: regs.sbp = val; break;
                case processor_register_opcode_mods::SEP: regs.sep = val; break;
                case processor_register_opcode_mods::SIDXP: regs.sidxp = val; break;
                case processor_register_opcode_mods::SYS: regs.sys = val; break;
                case processor_register_opcode_mods::CPU_FLAGS: regs.cpu_flags = static_cast<flag8b_t>(val); break;
                case processor_register_opcode_mods::LR: regs.lr = val; break;
                case processor_register_opcode_mods::LEV: regs.lev = val; break;
                case processor_register_opcode_mods::SCHP: processor.getGlobalRegisters().schp = val; break;
                case processor_register_opcode_mods::IHP: processor.getGlobalRegisters().ihp = val; break;
                case processor_register_opcode_mods::KLIM: processor.getGlobalRegisters().klim = val; break;
                case processor_register_opcode_mods::PRIVILEGE_FLAGS: regs.privilege_flags = static_cast<flag8b_t>(val); break;
                default: break;
            }
        }
    }

    static bool load_inst(VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction)
    {
        auto dest = instruction.desc.register_modified0;
        auto src_addr_reg = instruction.desc.register_modified1;
        auto addr = get_reg_value(processor, thisCore, src_addr_reg, instruction.immediate0);

        auto val = processor.getVirtualMemoryController().readNumberAtAddress<working_word_t>(addr);
        set_reg_value(processor, thisCore, dest, val);
        return true;
    }

    static bool mov_inst(VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction)
    {
        auto dest = instruction.desc.register_modified0;
        auto src = instruction.desc.register_modified1;
        auto val = get_reg_value(processor, thisCore, src, instruction.immediate0);
        set_reg_value(processor, thisCore, dest, val);
        return true;
    }


    static bool jmp_inst(VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction)
    {
        auto reg = instruction.desc.register_modified0;

        virtual_address_t addre = UINT64_MAX;

        if (reg == processor_register_opcode_mods::IMM)
            addre = instruction.immediate0;
        else if (reg == processor_register_opcode_mods::CEV)
        {
            addre = thisCore.getCoreRegisters().cev;
        }
        else if (reg == processor_register_opcode_mods::LR)
        {
            addre = thisCore.getCoreRegisters().lr;
            thisCore.getReturnStack().pop();
        }
        else
        {
            if (reg >= processor_register_opcode_mods::R0 && reg <= processor_register_opcode_mods::R14)
            {
                addre = thisCore.getCoreRegisters().gregisters[static_cast<std::size_t>(reg) - static_cast<std::size_t>(processor_register_opcode_mods::R0)];
            }
            else if (reg >= processor_register_opcode_mods::A0 && reg <= processor_register_opcode_mods::A5)
            {
                addre = thisCore.getCoreRegisters().aregisters[static_cast<std::size_t>(reg) - static_cast<std::size_t>(processor_register_opcode_mods::A0)];
            }
            else if (reg >= processor_register_opcode_mods::RT0 && reg <= processor_register_opcode_mods::RT5)
            {
                addre = thisCore.getCoreRegisters().rt_registers[static_cast<std::size_t>(reg) - static_cast<std::size_t>(processor_register_opcode_mods::RT0)];
            }
        }
        //std::println("jump to {:#x}",  static_cast<working_word_t>(addre));

        thisCore.getCoreRegisters().ip = addre;
        return true;
    }

    static bool call_inst(VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction)
    {
        thisCore.getCoreRegisterStash().push(thisCore.getCoreRegisters());
        thisCore.getReturnStack().push(thisCore.getCoreRegisters().ip);
        thisCore.getCoreRegisters().lr = thisCore.getReturnStack().top();
        //std::println("call");
        return jmp_inst(processor, thisCore, instruction);
    }

    static bool ret_inst(VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction)
    {
        if (!thisCore.getCoreRegisterStash().empty())
        {
            for (std::size_t i = 0; i < thisCore.getCoreRegisters().gregisters.size(); i++)
            {
                thisCore.getCoreRegisters().gregisters[i] = thisCore.getCoreRegisterStash().top().gregisters[i];
            }
            thisCore.getCoreRegisterStash().pop();
        }
        else if (thisCore.getCoreRegisterStash().empty())
            return false;

        thisCore.getCoreRegisters().ip = thisCore.getReturnStack().top();
        thisCore.getReturnStack().pop();
        if (!thisCore.getReturnStack().empty())
        {
            thisCore.getCoreRegisters().lr = thisCore.getReturnStack().top();
        }
        //std::println("ret");
        return true;
    }

    std::unordered_map<opcode_description_t, std::function<vm_opcode_backed_callback_rf>> opcodes = {
        {
            {
                UINT8_MAX,
                UINT16_MAX, //db_test
            },
            [](VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction) -> bool {
                thisCore.getCoreRegisters().ip = 0x444455656; // Blow up to see if it works
                return true;
            }
        },
        {
            {
                0x4D,
                0xC1, //nop
            },
            [](VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction) -> bool {
                //nop
                using std::literals::operator ""us;
                std::this_thread::sleep_for(40us);
                //std::printf("nop\n");
                return true;
            }
        },
        {
            {
                0x1,
                0x41, // jmp
            },
            &jmp_inst
        },
        {
            {
                0x1,
                0x42, // jeq
            },
            [](VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction) -> bool {
                if (thisCore.getCoreRegisters().isCpuFlagSet(cpu_flags::Z))
                {
                    jmp_inst(processor, thisCore, instruction);
                }
                return true;
            }
        },
        {
                {
                    0x1,
                    0x43, // jnq
                },
                [](VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction) -> bool {
                    if (!thisCore.getCoreRegisters().isCpuFlagSet(cpu_flags::Z))
                    {
                        jmp_inst(processor, thisCore, instruction);
                    }
                    return true;
                }
        },
        {
            {
                0x01,
                0x0151, // call imm
            },
            call_inst
        },
        {
            {
                0x01,
                0x0152, // ret
            },
            ret_inst
        },
        {
            {
                0x01,
                0x1151, // calleq
            },
            [](VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction) -> bool {
                if (thisCore.getCoreRegisters().isCpuFlagSet(cpu_flags::Z))
                {
                    call_inst(processor, thisCore, instruction);
                }
                return true;
            }
        },
        {
            {
                0x01,
                0x1152, // reteq
            },
            [](VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction) -> bool {
                if (thisCore.getCoreRegisters().isCpuFlagSet(cpu_flags::Z))
                {
                    ret_inst(processor, thisCore, instruction);
                }
                return true;
            }
        },
        {
                {
                    0x01,
                    0x2151, // callnq
                },
                [](VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction) -> bool {
                    if (!thisCore.getCoreRegisters().isCpuFlagSet(cpu_flags::Z))
                    {
                        call_inst(processor, thisCore, instruction);
                    }
                    return true;
                }
        },
        {
                {
                    0x01,
                    0x2152, // retnq
                },
                [](VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction) -> bool {
                    if (!thisCore.getCoreRegisters().isCpuFlagSet(cpu_flags::Z))
                    {
                        ret_inst(processor, thisCore, instruction);
                    }
                    return true;
                }
        },
        {
            {
                0,
                0, // endvm
            },
            [](VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction) -> bool {
                //std::println("\'endvm\'(ip=0x{:X}) instruction hit Halting core({})", thisCore.getCoreRegisters().ip - sizeof(processor_instruction_t), thisCore.getCoreRegisters().core_id);
                //thisCore.changeCoreState(VirtualCoreState::HALTED);
                throw VirtualVmEndException(std::format("\'endvm\'(ip=0x{:X}) instruction hit Halting core({})", thisCore.getCoreRegisters().ip - sizeof(processor_instruction_t), thisCore.getCoreRegisters().core_id));
            }
        },
        {
            {
                0x64,
                0x488, // mov
            },
            &mov_inst
        },
        {
            {
                0x64,
                0x2 // ld.64
            },
            &load_inst
        },
        {
            {
                1,
                UINT16_MAX,
            },
            &vmctl_inst
        },
        {
            {
                0x1,
                0x798
            },
            [](VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction) -> bool {
                working_word_t a = get_reg_value(processor, thisCore, instruction.desc.register_modified0, instruction.immediate0);
                working_word_t b = instruction.desc.register_modified0 != processor_register_opcode_mods::IMM ?
                get_reg_value(processor, thisCore, instruction.desc.register_modified1, instruction.immediate0)
                :  get_reg_value(processor, thisCore, instruction.desc.register_modified1, instruction.immediate1);
                //std::println("({} == {}) = {}", a, b, a == b);
                if (a == b)
                {
                    thisCore.getCoreRegisters().setCpuFlag(cpu_flags::Z);
                }
                else
                {
                    thisCore.getCoreRegisters().clearCpuFlag(cpu_flags::Z);
                }

                return true;
            },
        }
    };
}

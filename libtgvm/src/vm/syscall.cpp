//
// Created by tete on 11/24/26.
//
#include <libtgvm/vm/VirtualProcessor.hpp>

namespace libtgvm::vm
{
    working_word_t get_reg_value(VirtualProcessor& processor, VirtualCore& core, processor_register_opcode_mods reg, working_word_t imm);
    void set_reg_value(VirtualProcessor& processor, VirtualCore& core, processor_register_opcode_mods reg, working_word_t val);

    bool syscall_inst(VirtualProcessor& processor, VirtualCore& thisCore, processor_instruction_t instruction)
    {
        const auto schp = processor.getGlobalRegisters().schp;

        auto sys = thisCore.getCoreRegisters().sys;

        virtual_address_t temp = 0;
        working_word_t len = 0;

        const auto& mem = processor.getVirtualMemoryController();

        for (; temp != UINT64_MAX; len++)
        {

            temp = mem.readNumberAtAddress<virtual_address_t>(schp+(sizeof(virtual_address_t)*len));
        }

        if (thisCore.getCoreRegisters().sys >= len)
        {
            throw VirtualHardwareInterruptException(std::format("syscall({}) table over run", sys), ProcessorFaults::SYSCALL_TABLE_OVER_RUN);
        }

        thisCore.getCoreRegisters().setPrivilegeFlag(privilege_flags::P);

        thisCore.getReturnStack().push(thisCore.getCoreRegisters().ip);
        thisCore.getCoreRegisterStash().push(thisCore.getCoreRegisters());
        //std::println("schp(0x{:X}) sys({})", schp, sys);
        thisCore.getCoreRegisters().ip = mem.readNumberAtAddress<virtual_address_t>(schp+(sizeof(virtual_address_t)*sys));

        return true;
    }
}
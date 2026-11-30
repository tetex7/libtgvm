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
#include "libtgvm/vm/VirtualProcessor.hpp"

#include <functional>
#include <map>
#include <print>

namespace libtgvm::vm
{
    void VirtualCore::changeCoreState(VirtualCoreState state)
    {
        this->_core_state = state;
    }

    void VirtualCore::doNxStackChk() const
    {
        if (this->_core_registers.sbp == 0 || this->_core_registers.sep == 0) return;
        if (this->_core_registers.ip <= this->_core_registers.sep && this->_core_registers.ip >= this->_core_registers.sbp)
            throw VirtualHardwareInterruptException("Instruction pointer is within stack bounds", ProcessorFaults::NX_VIOLATION);
    }

    bool VirtualCore::doKlimChk(virtual_address_t address, register_t klim) const
    {
        if (!this->getCoreRegisters().isPrivilegeFlagSet(privilege_flags::P) &&
            klim >= address
        )
        {
            return false;
        }
        return true;
    }
    void VirtualCore::vmInterrupt(
        virtual_address_t ihp,
        register_t sysNumber,
        register_t a1,
        register_t a2,
        register_t a3,
        register_t a4,
        register_t a5)
    {
        this->getCoreRegisterStash().push(this->getCoreRegisters());
        this->_core_registers.sys = sysNumber;
        this->_core_registers.a0 = this->_core_registers.ip; // the instruction pointer as an argument
        this->_core_registers.a1 = a1;
        this->_core_registers.a2 = a2;
        this->_core_registers.a3 = a3;
        this->_core_registers.a4 = a4;
        this->_core_registers.a5 = a5;
        this->_return_stack.push(this->_core_registers.ip);
        this->_core_registers.ip = ihp;
    }

    void VirtualCore::run(VirtualProcessor& thisProcessor)
    {
        //this->getCoreRegisters().setCpuFlag(privilege_flags::N);
        while (this->_core_state.load() != VirtualCoreState::HALTED)
        {
            //std::println("p({})", this->getCoreRegisters().isCpuFlagSet(privilege_flags::P));
            if (this->_core_state.load() == VirtualCoreState::SUSPENDED)
            {
                using std::literals::operator ""us;
                std::this_thread::sleep_for(44us);
                continue;
            }
            lock_type_t lock(_core_lock);
            try
            {
                if ((++this->getCoreRegisters().rb1) == 0)
                {
                    throw VirtualHardwareInterruptException("rb1 roll over", UINT16_MAX, false);
                }

                if (this->_core_registers.isPrivilegeFlagSet(privilege_flags::N))
                    doNxStackChk();

                const VirtualReadWriteIncrementMemoryHelper helper = {
                    thisProcessor.getVirtualMemoryController(),
                    this->_core_registers.ip
                };

                //has Auto endian correction
                processor_instruction_t instruction = {
                    {
                        {
                            helper.readNumberAtIp<byte_t>(),
                            helper.readNumberAtIp<std::uint16_t>(),
                        },
                        // Register modifiers are always one byte
                        helper.readTypeAtIp<processor_register_opcode_mods>(),
                        helper.readTypeAtIp<processor_register_opcode_mods>(),
                        helper.readTypeAtIp<processor_register_opcode_mods>(),
                        helper.readTypeAtIp<processor_register_opcode_mods>(),
                    },
                    helper.readNumberAtIp<working_word_t>(),
                    helper.readNumberAtIp<working_word_t>(),
                };

                if (!thisProcessor._opcodes.contains(instruction.desc.opcode))
                    throw VirtualHardwareInterruptException(
                        std::format("Malformed instruction: prefix:0x{:X} opcode:0x{:X}", static_cast<byte_t>(instruction.desc.opcode.prefix), static_cast<std::uint16_t>(instruction.desc.opcode.opcode)),
                        ProcessorFaults::MALFORMED_INSTRUCTION
                    );

                if (!thisProcessor._opcodes[instruction.desc.opcode](thisProcessor, *this, instruction))
                {
                    throw VirtualHardwareInterruptException("Instruction failed execution", ProcessorFaults::UNKNOWN);
                }
            }
            catch (VirtualMachineException& ex)
            {
                if (auto* exception = dynamic_cast<VirtualVmEndException*>(&ex); exception != nullptr)
                {
                    return;
                }

                if (auto* exception = dynamic_cast<VirtualInterruptException*>(&ex); exception != nullptr)
                {
                    if (const auto* interrupt = dynamic_cast<VirtualHardwareInterruptException*>(exception); interrupt != nullptr)
                    {
                        if (interrupt->isError())
                        {
                            std::println(
                                "exception occurred in core({}) (ip=0x{:X}) Triggering interrupt(ihp=0x{:X}, sys={})\n\twhat(): {}",
                                this->_core_registers.core_id,
                                this->_core_registers.ip,
                                thisProcessor._global_registers.ihp,
                                interrupt->getIntNum(),
                                interrupt->what()
                            );
                        }
                        if (this->getCoreRegisters().isCpuFlagSet(cpu_flags::I))
                        {
                            vmInterrupt(
                                thisProcessor.getGlobalRegisters().ihp,
                                exception->getIntNum()
                            );
                        }
                        else
                        {
                            this->getCoreRegisters().hlev = exception->getIntNum();
                        }
                    }
                    // ReSharper disable once CppDeclarationHidesLocal
                    else if (auto* interrupt = dynamic_cast<VirtualSoftwareInterruptException*>(exception); interrupt != nullptr)
                    {
                        if (this->getCoreRegisters().isCpuFlagSet(cpu_flags::I))
                        {
                            vmInterrupt(
                                thisProcessor.getGlobalRegisters().ihp,
                                exception->getIntNum()
                            );
                        }
                        else
                        {
                            this->getCoreRegisters().lev = exception->getIntNum();
                        }
                    }
                    continue;
                }
                //Let's degrade it down to a runtime exception
                throw std::runtime_error(ex.what());
            }
        }
    }

    core_registers_t& VirtualCore::getCoreRegisters()
    {
        lock_type_t lock(_core_lock);
        return this->_core_registers;
    }

    core_registers_t VirtualCore::getCoreRegisters() const
    {
        lock_type_t lock(_core_lock);
        return this->_core_registers;
    }

    std::stack<virtual_address_t>& VirtualCore::getReturnStack()
    {
        lock_type_t lock(_core_lock);
        return _return_stack;
    }

    AtomicVirtualCoreState& VirtualCore::getCoreState()
    {
        lock_type_t lock(_core_lock);
        return this->_core_state;
    }

    VirtualCoreState VirtualCore::getCoreState() const
    {
        lock_type_t lock(_core_lock);
        return this->_core_state.load();
    }

    std::stack<core_registers_t>& VirtualCore::getCoreRegisterStash()
    {
        lock_type_t lock(_core_lock);
        return  this->_core_register_stash;
    }

    VirtualCoreLocalStorage& VirtualCore::getVirtualCoreLocalStorage() const
    {
        return const_cast<VirtualCoreLocalStorage&>(this->_core_local_storage);
    }

    VirtualCoreLocalStorage& VirtualCore::getVirtualCoreLocalStorage()
    {
        return this->_core_local_storage;
    }

    VirtualCore::VirtualCore(
        const core_registers_t& core_registers,
        const std::stack<virtual_address_t>& return_stack,
        VirtualCoreState core_state,
        const std::stack<core_registers_t>& core_register_stash)
    : _core_registers(core_registers),
      _return_stack(return_stack),
      _core_lock(),
      _core_thread(),
      _core_state(core_state),
      _core_register_stash(core_register_stash)
    {}

    void VirtualCore::initialize(VirtualProcessor& thisProcessor, cid_t cid)
    {
        this->_core_state = VirtualCoreState::SUSPENDED;
        this->_core_registers.core_id = cid;
        this->_core_thread = std::thread(
            [&]() {
                this->run(thisProcessor);
            }
        );
    }

    VirtualCore::~VirtualCore()
    {
        if (_core_thread.has_value())
        {
            _core_state.store(VirtualCoreState::HALTED); // signal the thread to exit
            _core_thread->join();
        }
    }

    extern std::unordered_map<opcode_description_t, std::function<vm_opcode_backed_callback_rf>> opcodes;
    VirtualProcessor::VirtualProcessor(std::size_t mem_size)
    : _memory(mem_size), _cores(), _global_registers(), _opcodes(opcodes), _new_cid(0)
    {
        std::memset(&_global_registers, 0, sizeof(processor_registers_t));
        _cores.insert({_main_core_id, VirtualCore()});

        _cores[_main_core_id].getCoreRegisters().cev = 0;
        _cores[_main_core_id].getCoreRegisters().ip = 0;
        _cores[_main_core_id].getCoreRegisters().setPrivilegeFlag(privilege_flags::P);
        _cores[_main_core_id].getCoreRegisters().setPrivilegeFlag(privilege_flags::N);
        _cores.at(_main_core_id).getCoreRegisters().setCpuFlag(cpu_flags::I);
        _cores[_main_core_id].getCoreRegisters().core_id = _main_core_id;
        _cores[_main_core_id].getCoreState() = VirtualCoreState::SUSPENDED;
    }

    VirtualMemory& VirtualProcessor::getVirtualMemoryController()
    {
        return _memory;
    }

    processor_registers_t& VirtualProcessor::getGlobalRegisters()
    {
        return this->_global_registers;
    }

    VirtualCore& VirtualProcessor::getMainCore()
    {
        return this->_cores[_main_core_id];
    }

    VirtualCore& VirtualProcessor::mkNewCore(virtual_address_t entryPoint, std::optional<cid_t> forkFrom)
    {
        cid_t this_cid = ++_new_cid;
        _cores.insert({this_cid, VirtualCore()});
        _cores[this_cid].initialize(*this, this_cid);

        _cores[this_cid].getCoreRegisters().ip = entryPoint;
        _cores[this_cid].getCoreRegisters().cev = entryPoint;
        _cores[this_cid].getCoreRegisters().setPrivilegeFlag(privilege_flags::P);
        _cores[this_cid].getCoreRegisters().setCpuFlag(cpu_flags::I);
        _cores[this_cid].getCoreRegisters().setPrivilegeFlag(privilege_flags::N);
        _cores[this_cid].getCoreRegisters().core_id = this_cid;

        if (forkFrom.has_value() && _cores.contains(forkFrom.value()))
        {
            _cores[this_cid].getCoreRegisters().a0 = _cores[forkFrom.value()].getCoreRegisters().a0;
            _cores[this_cid].getCoreRegisters().a1 = _cores[forkFrom.value()].getCoreRegisters().a1;
            _cores[this_cid].getCoreRegisters().a2 = _cores[forkFrom.value()].getCoreRegisters().a2;
            _cores[this_cid].getCoreRegisters().a3 = _cores[forkFrom.value()].getCoreRegisters().a3;
            _cores[this_cid].getCoreRegisters().a4 = _cores[forkFrom.value()].getCoreRegisters().a4;
            _cores[this_cid].getCoreRegisters().a5 = _cores[forkFrom.value()].getCoreRegisters().a5;
            _cores[this_cid].getCoreRegisters().privilege_flags = _cores[forkFrom.value()].getCoreRegisters().privilege_flags;
            _cores[this_cid].getCoreRegisters().cpu_flags = _cores[forkFrom.value()].getCoreRegisters().cpu_flags;
        }

        return _cores[this_cid];
    }

    void VirtualProcessor::run()
    {
        _cores[_main_core_id].getCoreState().store(VirtualCoreState::RUNNING);
        _cores.at(_main_core_id).run(*this);
        for (auto& [_, core] : _cores)
        {
            core.getCoreState().store(VirtualCoreState::HALTED);
        }
    }
}

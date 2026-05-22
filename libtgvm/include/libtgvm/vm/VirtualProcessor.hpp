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

#ifndef TGVM_VIRTUALPROCESSOR_HPP
#define TGVM_VIRTUALPROCESSOR_HPP
#include <libtgvm/vm_registers.hpp>
#include <libtgvm/vm/VirtualMemory.hpp>
#include <libtgvm/vm/VirtualInterruptException.hpp>
#include <libtgvm/vm/VirtualCoreLocalStorage.hpp>
#include <array>
#include <stack>
#include <atomic>
#include <map>
#include <mutex>
#include <thread>
#include <optional>


namespace libtgvm::vm
{

    enum class VirtualCoreState : std::uint8_t
    {
        SUSPENDED,
        RUNNING,
        HALTED
    };

    using AtomicVirtualCoreState = std::atomic<VirtualCoreState>;

    class TGVM_PUB_API_OPEN VirtualCore final
    {
    private: // types
        using mutex_type_t = std::recursive_mutex;
        using lock_type_t = std::lock_guard<mutex_type_t>;
    private: // Internal state and helpers
        core_registers_t _core_registers;
        std::stack<virtual_address_t> _return_stack;
        mutable mutex_type_t _core_lock;
        std::optional<std::thread> _core_thread;
        AtomicVirtualCoreState _core_state;
        VirtualCoreLocalStorage _core_local_storage;
        std::stack<core_registers_t> _core_register_stash;

        void doNxStackChk() const;

        bool doKlimChk(virtual_address_t address, register_t klim) const;

    public:
        void vmInterrupt(
            virtual_address_t ihp,
            register_t sysNumber,
            register_t a1 = 0,
            register_t a2 = 0,
            register_t a3 = 0,
            register_t a4 = 0,
            register_t a5 = 0
        );



        void changeCoreState(VirtualCoreState state);

        void run(VirtualProcessor& thisProcessor);

        core_registers_t& getCoreRegisters();

        [[nodiscard]]
        core_registers_t getCoreRegisters() const;

        std::stack<virtual_address_t>& getReturnStack();

        AtomicVirtualCoreState& getCoreState();

        [[nodiscard]]
        VirtualCoreState getCoreState() const;

        std::stack<core_registers_t>& getCoreRegisterStash();

        VirtualCoreLocalStorage& getVirtualCoreLocalStorage() const;
        VirtualCoreLocalStorage& getVirtualCoreLocalStorage();

        explicit VirtualCore()
        :   _core_registers(),
            _return_stack(),
            _core_lock(),
            _core_thread(),
            _core_state(VirtualCoreState::HALTED),
            _core_register_stash()
        {
            std::memset(&_core_registers, 0, sizeof(core_registers_t));
        }

        VirtualCore(VirtualCore&& core) noexcept
        :   _core_registers(core._core_registers),
            _return_stack(std::move(core._return_stack)),
            _core_lock(),
            _core_thread(std::move(core._core_thread)),
            _core_state(core._core_state.load()),
            _core_register_stash(std::move(core._core_register_stash))
        {}

        VirtualCore(
            const core_registers_t& core_registers,
            const std::stack<virtual_address_t>& return_stack,
            VirtualCoreState core_state,
            const std::stack<core_registers_t>& core_register_stash
        );

        void initialize(VirtualProcessor& thisProcessor, cid_t cid);
        ~VirtualCore();
    };

    class TGVM_PUB_API_OPEN VirtualProcessor
    {
    public:
        static constexpr std::size_t START_MEM_SIZE = 254000;
    private:
        VirtualMemory _memory;
        std::unordered_map<cid_t, VirtualCore> _cores;
        processor_registers_t _global_registers;
        std::unordered_map<opcode_description_t, std::function<vm_opcode_backed_callback_rf>> _opcodes;

        static constexpr cid_t _main_core_id = 0;
        cid_t _new_cid;
    public:
        explicit VirtualProcessor(std::size_t mem_size = START_MEM_SIZE);

        VirtualMemory& getVirtualMemoryController();

        processor_registers_t& getGlobalRegisters();

        VirtualCore& getMainCore();

        VirtualCore& mkNewCore(virtual_address_t entryPoint, std::optional<cid_t> forkFrom = std::optional<cid_t>());

        void run();
        friend class VirtualCore;
        virtual ~VirtualProcessor() = default;
    };
}

#endif //VIRTUALPROCESSOR_HPP

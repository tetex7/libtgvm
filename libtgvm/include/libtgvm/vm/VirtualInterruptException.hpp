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
// Created by tete on 12/17/2025.
//
#pragma once

#ifndef TGVM_VIRTUALEXCEPTION_HPP
#define TGVM_VIRTUALEXCEPTION_HPP
#include <libtgvm/types.hpp>
#include <libtgvm/vm/VirtualMachineException.hpp>
#include <libtgvm/vm_registers.hpp>

namespace libtgvm::vm
{
    namespace ProcessorFaults
    {
        constexpr register_t UNKNOWN = 1;
        constexpr register_t NX_VIOLATION = 2;
        constexpr register_t MEMORY_ACCESS_VIOLATION = 3;
        constexpr register_t MALFORMED_INSTRUCTION = 4;
        constexpr register_t VMCTL_ERROR = 5;
        constexpr register_t STACK_ACCESS_VIOLATION = 6;
        constexpr register_t REGISTER_ACCESS_VIOLATION = 7;
    }

    class TGVM_PUB_API_OPEN VirtualInterruptException : public VirtualMachineException
    {
    private:
        const register_t _intNum;
        //const core_registers_t _coreReg;
    protected:
        explicit VirtualInterruptException(const std::string& msg, register_t intNum) noexcept;
    public:

        [[nodiscard]] register_t getIntNum() const;
        //[[nodiscard]] core_registers_t getCoreReg() const;

        ~VirtualInterruptException() override = default;
    };

    class TGVM_PUB_API_OPEN VirtualSoftwareInterruptException final : public VirtualInterruptException
    {
    public:
        explicit VirtualSoftwareInterruptException(const std::string& msg, register_t intNum) noexcept;

        ~VirtualSoftwareInterruptException() override = default;
    };

    class TGVM_PUB_API_OPEN VirtualHardwareInterruptException final : public VirtualInterruptException
    {
    public:
        explicit VirtualHardwareInterruptException(const std::string& msg, register_t intNum) noexcept;

        ~VirtualHardwareInterruptException() override = default;
    };
}

#endif //TGVM_VIRTUALEXCEPTION_HPP

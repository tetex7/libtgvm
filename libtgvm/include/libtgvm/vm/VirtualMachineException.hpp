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
// Created by tete on 05/11/2026.
//
#pragma once

#ifndef LIBTGVM_VIRTUALMACHINEEXCEPTION_HPP
#define LIBTGVM_VIRTUALMACHINEEXCEPTION_HPP
#include <stdexcept>
#include <libtgvm/types.hpp>

namespace libtgvm::vm
{
    class TGVM_PUB_API_OPEN VirtualMachineException : public std::runtime_error
    {
    //public:
    protected:
        explicit VirtualMachineException(const std::string& message);
    public:
        ~VirtualMachineException() override = default;
    };

    class TGVM_PUB_API_OPEN VirtualVmEndException final : public VirtualMachineException
    {
    public:
        explicit VirtualVmEndException(const std::string& message);
        ~VirtualVmEndException() override = default;
    };
}

#endif //LIBTGVM_VIRTUALMACHINEEXCEPTION_HPP

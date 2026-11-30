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

#include "libtgvm/vm/VirtualInterruptException.hpp"
namespace libtgvm::vm
{
    VirtualInterruptException::VirtualInterruptException(const std::string& msg, register_t intNum, bool error) noexcept
    : VirtualMachineException(msg), _intNum(intNum), _is_error(error) {}

    register_t VirtualInterruptException::getIntNum() const noexcept
    {
        return _intNum;
    }

    bool VirtualInterruptException::isError() const noexcept
    {
        return _is_error;
    }

    VirtualSoftwareInterruptException::VirtualSoftwareInterruptException(const std::string& msg,
                                                                         register_t intNum, bool error) noexcept
    : VirtualInterruptException(msg, intNum, error){}

    VirtualHardwareInterruptException::VirtualHardwareInterruptException(const std::string& msg,
        register_t intNum, bool error) noexcept
    : VirtualInterruptException(msg, intNum, error){}
    /*core_registers_t VirtualInterruptException::getCoreReg() const
    {
        return _coreReg;
    }*/
}

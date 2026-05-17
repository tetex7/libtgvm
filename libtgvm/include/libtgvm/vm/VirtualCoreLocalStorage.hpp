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
// Created by tete on 05/16/2026.
//
#pragma once

#ifndef LIBTGVM_VIRTUALCORELOCALSTORAGE_HPP
#define LIBTGVM_VIRTUALCORELOCALSTORAGE_HPP
#include <libtgvm/vm/VirtualMemory.hpp>

namespace libtgvm::vm
{
    class VirtualCoreLocalStorage : public VirtualMemory
    {
    protected:
        using VirtualMemory::bulkFixSizeWriteIn;
        using VirtualMemory::bulkWriteIn;
        using VirtualMemory::writeInProgramImg;
        using VirtualMemory::resize;
    public:
        VirtualCoreLocalStorage();
        ~VirtualCoreLocalStorage() override = default;
    };
}

#endif //LIBTGVM_VIRTUALCORELOCALSTORAGE_HPP

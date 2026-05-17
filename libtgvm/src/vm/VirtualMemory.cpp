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
// Created by tete on 12/10/2025.
//
#include <libtgvm/vm/VirtualMemory.hpp>
#include <fstream>

namespace libtgvm::vm
{
    VirtualMemory::VirtualMemory(std::size_t sizeInBytes)
    : _memory_buff(sizeInBytes){}

    void VirtualMemory::resize(std::size_t newSizeInBytes)
    {
        lock_type_t lock(_memory_lock);
        _memory_buff.resize(newSizeInBytes, 0);
    }

    std::size_t VirtualMemory::getSize() const
    {
        lock_type_t lock(_memory_lock);
        return _memory_buff.size();
    }

    void VirtualMemory::bulkWriteIn(const std::span<byte_t>& span, virtual_address_t offset)
    {
        lock_type_t lock(_memory_lock);
        if(offset + span.size() > _memory_buff.size())
            throw VirtualHardwareInterruptException(
                std::format("Virtual memory: write {:#x} bytes at {:#x} out of bounds (memsize={:#x})",
                            span.size(), offset, _memory_buff.size()),
                ProcessorFaults::MEMORY_ACCESS_VIOLATION
            );
        std::memcpy(&_memory_buff[offset], span.data(), span.size());
    }

    void VirtualMemory::writeInProgramImg(const tgasm::TgImageFile& img)
    {
        lock_type_t lock(_memory_lock);
        _memory_buff.resize(img.getData().size());
        std::memcpy(_memory_buff.data(), img.getData().data(), img.getData().size());
    }

    byte_t VirtualMemory::readByteAtAddress(virtual_address_t address) const
    {
        lock_type_t lock(_memory_lock);
        if (address >= _memory_buff.size())
            throw std::runtime_error(
                std::format("Virtual memory: read byte at {:#x} out of bounds (memsize={:#x})",
                                address, _memory_buff.size())
                );

        return _memory_buff[address];
    }

    void VirtualMemory::writeByteAtAddress(virtual_address_t address, byte_t value)
    {
        lock_type_t lock(_memory_lock);
        if (address >= _memory_buff.size())
            throw VirtualHardwareInterruptException(
                std::format("Virtual memory: write byte at {:#x} out of bounds (memsize={:#x})",
                address, _memory_buff.size()),
                ProcessorFaults::MEMORY_ACCESS_VIOLATION
            );

        _memory_buff[address] = value;
    }

    byte_t VirtualMemory::readByteAtAddress(virtual_address_t address, virtual_address_t& ip) const
    {
        byte_t temp = readByteAtAddress(address);
        ++ip;
        return temp;
    }

    std::vector<byte_t> VirtualMemory::dumpBuff() const
    {
        lock_type_t lock(_memory_lock);
        return this->_memory_buff;
    }

    void VirtualMemory::dumpToBin(const std::string& path)
    {
        std::ofstream out(path, std::ios::binary);
        out.write(reinterpret_cast<char*>(_memory_buff.data()), _memory_buff.size());
        out.close();
    }

    bool VirtualMemory::isRangeValid(virtual_address_t addr, size_t size) const
    {
        lock_type_t lock(_memory_lock);
        if (addr + size > _memory_buff.size())
            return false;
        if (!isValidAddress(addr))
            return false;
        return true;
    }

    bool VirtualMemory::isValidAddress(virtual_address_t address) const
    {
        lock_type_t lock(_memory_lock);
        if (address >= _memory_buff.size())
            return false;
        return true;
    }

    void VirtualMemory::throwOutOfBounds(virtual_address_t addr, size_t size, size_t memSize)
    {
        throw VirtualHardwareInterruptException(std::format(
            "Virtual memory: access {:#x} bytes at {:#x} out of bounds (memsize={:#x})",
            size, addr, memSize
        ), ProcessorFaults::MEMORY_ACCESS_VIOLATION);
    }
}

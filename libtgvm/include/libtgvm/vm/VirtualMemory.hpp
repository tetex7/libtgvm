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

#ifndef TGVM_VIRTUALMEMORY_HPP
#define TGVM_VIRTUALMEMORY_HPP
#include <vector>
#include <libtgvm/types.hpp>
#include <libtgvm/vm/VirtualInterruptException.hpp>
#include <libtgvm/tgasm/TgImageFile.hpp>
#include <stdexcept>
#include <format>
#include <cstring>
#include <mutex>
#include <print>

namespace libtgvm::vm
{
    class TGVM_PUB_API_OPEN VirtualMemory
    {
    protected: //types
        using mutex_type_t = std::recursive_mutex;
        using lock_type_t = std::lock_guard<mutex_type_t>;
    public: //endianss
        constexpr static std::endian host_endian = std::endian::native;
        constexpr static std::endian vm_endian = std::endian::little; // Little for now since the test ROM was written with little

        //static_assert(host_endian != vm_endian);


        template<std::integral T> requires std::is_trivially_copyable_v<T>
        static T swapEndian(T value, std::endian from, std::endian to)
        {
            //std::println("{}, f{}, t{}", value, static_cast<int>(from), static_cast<int>(to));
            if (from == to)
                return value; // No swap needed
            return std::byteswap(value);
        }

        template<std::integral T> requires std::is_trivially_copyable_v<T>
        static T toEndian(T value, std::endian targetEndian)
        {
            return swapEndian(value, std::endian::native, targetEndian);
        }

        template<std::integral T> requires std::is_trivially_copyable_v<T>
        static T fromEndian(T value, std::endian sourceEndian)
        {
            return swapEndian(value, sourceEndian, std::endian::native);
        }
    private:
        std::vector<byte_t> _memory_buff;
        mutable mutex_type_t _memory_lock;
    protected:
        [[noreturn]] static void throwOutOfBounds(virtual_address_t addr, size_t size, size_t memSize);
    public:
        explicit VirtualMemory(std::size_t sizeInBytes);
        void resize(std::size_t newSizeInBytes);
        std::size_t getSize() const;

        template<typename T, std::size_t N = sizeof(T)> requires std::is_trivially_copyable_v<T>
        T readTypeAtAddress(virtual_address_t address) const
        {
            lock_type_t lock(_memory_lock);
            if (address + N > _memory_buff.size())
                throw VirtualHardwareInterruptException(
                    std::format("Virtual memory: read {:#x} bytes at {:#x} out of bounds (memsize={:#x})",
                                N, address, _memory_buff.size()),
                    ProcessorFaults::MEMORY_ACCESS_VIOLATION
                );

            T out;
            std::memcpy(&out, &_memory_buff[address], N);
            return out;
        }

        /**
         * @tparam T The type to be read
         * @tparam N The size of type (Can be auto determined)
         * @param address The address to read from
         * @param ip A reference to the core's instruction pointer (Set it to the end of the Read)
         * @return The value read
         */
        template<typename T, std::size_t N = sizeof(T)> requires std::is_trivially_copyable_v<T>
        T readTypeAtAddress(virtual_address_t address, virtual_address_t& ip) const
        {
            lock_type_t lock(_memory_lock);
            T temp = readTypeAtAddress<T, N>(address);
            ip = address+N; // The new instruction pointer
            return temp;
        }

        template<typename T, std::size_t N = sizeof(T)> requires std::is_trivially_copyable_v<T>
        void writeTypeAtAddress(virtual_address_t address, const T& value)
        {
            lock_type_t lock(_memory_lock);
            if (address + N > _memory_buff.size())
                throw VirtualHardwareInterruptException(
                    std::format("Virtual memory: write {:#x} bytes at {:#x} out of bounds (memsize={:#x})",
                                N, address, _memory_buff.size()),
                    ProcessorFaults::MEMORY_ACCESS_VIOLATION
                );

            std::memcpy(&_memory_buff[address], &value, N);
        }

        template<std::size_t N>
        void bulkFixSizeWriteIn(const std::array<byte_t, N>& array, virtual_address_t offset)
        {
            lock_type_t lock(_memory_lock);
            if (offset + N > _memory_buff.size())
                throw VirtualHardwareInterruptException(
                    std::format("Virtual memory: write {:#x} bytes at {:#x} out of bounds (memsize={:#x})",
                                N, offset, _memory_buff.size()),
                    ProcessorFaults::MEMORY_ACCESS_VIOLATION
                );

            std::memcpy(&_memory_buff[offset], array.data(), N);
        }

        template<std::integral T, std::size_t N = sizeof(T)>
        T readNumberAtAddress(virtual_address_t address) const
        {
            return fromEndian<T>(readTypeAtAddress<T, N>(address), vm_endian);
        }

        template<std::integral T, std::size_t N = sizeof(T)> requires std::is_trivially_copyable_v<T>
        void writeNumberAtAddress(virtual_address_t address, T value)
        {
            writeTypeAtAddress<T, N>(address, toEndian<T>(value, vm_endian));
        }

        template<std::integral T, std::size_t N = sizeof(T)>
        T readNumberAtAddress(virtual_address_t address, virtual_address_t& ip) const
        {
            return fromEndian<T>(readTypeAtAddress<T, N>(address, ip), vm_endian);
        }

        void bulkWriteIn(const std::span<byte_t>& span, virtual_address_t offset);

        void writeInProgramImg(const tgasm::TgImageFile& img);

        byte_t readByteAtAddress(virtual_address_t address) const;
        void writeByteAtAddress(virtual_address_t address, byte_t value);

        byte_t readByteAtAddress(virtual_address_t address, virtual_address_t& ip) const;

        std::vector<byte_t> dumpBuff() const;

        void dumpToBin(const std::string& path);

        bool isRangeValid(virtual_address_t addr, size_t size) const;
        bool isValidAddress(virtual_address_t address) const;
        

        virtual ~VirtualMemory() = default;
    };

    class TGVM_PUB_API_OPEN VirtualReadWriteIncrementMemoryHelper final
    {
    private:
        VirtualMemory& _virtual_memory_ref;
        virtual_address_t& _ip_ref;
    public:
        inline VirtualReadWriteIncrementMemoryHelper(VirtualMemory& virtual_memory_ref, virtual_address_t& ip_ref)
        : _virtual_memory_ref(virtual_memory_ref), _ip_ref(ip_ref) {}


        [[nodiscard]]
        inline byte_t readByteAtIp() const
        {
            return _virtual_memory_ref.readByteAtAddress(_ip_ref, _ip_ref);
        }

        template<std::integral T, std::size_t N = sizeof(T)>
        T readNumberAtIp() const
        {
            return _virtual_memory_ref.readNumberAtAddress<T, N>(_ip_ref, _ip_ref);
        }

        template<typename T, std::size_t N = sizeof(T)> requires std::is_trivially_copyable_v<T>
        T readTypeAtIp() const
        {
            return _virtual_memory_ref.readTypeAtAddress<T, N>(_ip_ref, _ip_ref);
        }

        void writeByteAtIp(byte_t value)
        {
            _virtual_memory_ref.writeByteAtAddress(_ip_ref, value);
            _ip_ref += 1;
        }

        template<std::integral T, std::size_t N = sizeof(T)>
        void writeNumberAtIp(T value)
        {
            _virtual_memory_ref.writeNumberAtAddress<T, N>(_ip_ref, value);
            _ip_ref += N;
        }

        template<typename T, std::size_t N = sizeof(T)> requires std::is_trivially_copyable_v<T>
        void writeTypeAtAddress(const T& value)
        {
            _virtual_memory_ref.writeTypeAtAddress<T, N>(_ip_ref, value);
            _ip_ref += N;
        }

        VirtualReadWriteIncrementMemoryHelper(const VirtualReadWriteIncrementMemoryHelper&) = delete;
        VirtualReadWriteIncrementMemoryHelper(VirtualReadWriteIncrementMemoryHelper&&) = delete;
    };
}

#endif //TGVM_VIRTUALMEMORY_HPP

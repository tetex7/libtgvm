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
// Created by tete on 12/09/2025.
//

#ifndef TGVM_TYPES_H
#define TGVM_TYPES_H
#include <cstdint>
#include <cstddef>
#include <cstdarg>
#include <type_traits>
#include <array>
#include <libtgvm/tgvm_macros.h>

#ifndef TGVM_OPCODE_NAME_LEN
#define TGVM_OPCODE_NAME_LEN 20
#endif
#ifndef TGVM_MAGIC_LEN
#define TGVM_MAGIC_LEN 6
#endif

#ifndef TGVM_BIN_STRING_LEN
#define TGVM_BIN_STRING_LEN 100
#endif

#ifndef TGVM_OK
#define TGVM_OK 0
#endif
#ifndef TGVM_ERR
#define TGVM_ERR 1
#endif

namespace libtgvm
{
    typedef std::int8_t sbyte_t;
    typedef std::uint8_t byte_t;

    typedef std::int16_t sword_t;
    typedef std::uint16_t word_t;

    typedef std::int32_t sdword_t;
    typedef std::uint32_t dword_t;

    typedef std::int64_t sqword_t;
    typedef std::uint64_t qword_t;

    typedef std::size_t index_t;
    typedef std::size_t capacity_t;
    typedef std::size_t offset_t;

    typedef std::uintptr_t address_t;
    typedef std::intptr_t saddress_t;

    typedef bool bool_t;
    typedef bool_t flag_t;

    typedef byte_t flag8b_t;
    typedef word_t flag16b_t;
    typedef dword_t flag32b_t;
    typedef qword_t flag64b_t;

    /**
     * @brief A generic buffer
     */
    typedef byte_t* generic_buff_t;

    /**
     * @brief A generic Pointer
     */
    typedef void* generic_ptr_t;

    /**
     * @brief 16bit opcodes
     */
    typedef word_t opcode_t;

    /**
     * @brief an Assembler name for op-codes
     */
    typedef std::array<byte_t, TGVM_OPCODE_NAME_LEN> opcode_name_t;

    /**
     * @brief for string in bins files
     */
    typedef std::array<byte_t, TGVM_BIN_STRING_LEN> bin_string_t;



    namespace vm
    {
        /**
         * @brief The size of integer that can be worked on by mathematic OP codes
         */
        typedef std::uint64_t working_word_t;
        typedef std::int64_t working_sword_t;

        typedef working_word_t register_t;
        typedef working_word_t virtual_address_t;

        typedef working_word_t lev_t;

        using libtgvm::bool_t;
        using libtgvm::flag8b_t;
        using libtgvm::flag16b_t;
        using libtgvm::flag32b_t;
        using libtgvm::flag64b_t;

        //vm cpu Core ID
        typedef register_t cid_t;

        class VirtualProcessor;
        class VirtualCore;
        struct processor_instruction_t;
    }

    using vm_opcode_backed_callback_rf = bool(vm::VirtualProcessor& processor, vm::VirtualCore& thisCore, vm::processor_instruction_t instruction);
    using vm_opcode_backed_callback_f = std::add_pointer_t<vm_opcode_backed_callback_rf>;

    /**
     * @brief A segmented view of a qword for register access.
     *        Allows access as byte (8), word (16), and dword (32) components.
     *        Yes this does break strict aliasing No I do not care
     */
    typedef union TGVM_NO_IMPLICIT_PADDING qword_segmented_view_u
    {
        struct TGVM_NO_IMPLICIT_PADDING
        {
#if TGVM_CPU_LITTLE_ENDIAN
            byte_t   b8;
            word_t   w16;
            dword_t  dw32;
#else
            dword_t  dw32;
            word_t   w16;
            byte_t   b8;
#endif
        };
        byte_t bytes[sizeof(qword_t)];
        qword_t qw64;
    } qword_segmented_view_t;

    static_assert((sizeof(qword_t) == sizeof(qword_segmented_view_t)), "tgvm qword segmented view size_mismatch");
}

namespace tgvm = libtgvm;

#endif //TGVMTYPES_H
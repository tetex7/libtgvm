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
// Created by tete on 05/08/2026.
//

#ifndef LIBTGVM_TGIMGTYPES_HPP
#define LIBTGVM_TGIMGTYPES_HPP
#include <libtgvm/types.hpp>

namespace libtgvm::tgasm
{
    /**
     * @brief A string for magic
     */
    using img_magic_t = std::array<byte_t, 6>;
    constexpr std::size_t tgimg_magicLength = 6;

    constexpr img_magic_t tgimg_good_magic = {'\x7F', 'T', 'G', 'I', 'M', 'G'};

    struct TGVM_NO_IMPLICIT_PADDING TgImageHeader
    {

        img_magic_t magic; // '\x7F', 'T', 'G', 'I', 'M', 'G'
        std::endian vm_endian;
        word_t version;
        vm::virtual_address_t entry; // for future purposes
        flag_t custom_instructions;
        std::size_t codeLen;
        std::size_t codeOffset; // Just in case we have arbitrary data between this Header and the code
    };
}

#endif //LIBTGVM_TGIMGTYPES_HPP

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

#ifndef LIBTGVM_TGIMGFILE_HPP
#define LIBTGVM_TGIMGFILE_HPP
#include <vector>
#include <libtgvm/tgasm/tgimgTypes.hpp>
#include <filesystem>


namespace libtgvm::tgasm
{
    class TGVM_PUB_API_OPEN TgImageFile
    {
    private:
        std::filesystem::path _path;
        TgImageHeader _header;
        std::vector<std::uint8_t> _data;

        void processFile();
    public:
        explicit TgImageFile(const std::filesystem::path& path);

        [[nodiscard]] TgImageHeader getImageHeader() const;
        [[nodiscard]] std::vector<std::uint8_t> getData() const;
        [[nodiscard]] std::filesystem::path getPath() const;

        // Just in case
        virtual ~TgImageFile() = default;

    };
}

#endif //LIBTGVM_TGIMGFILE_HPP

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

#include <utility>
#include <fstream>
#include "libtgvm/tgasm/TgImageFile.hpp"
#include <array>
#include <print>

namespace libtgvm::tgasm
{
    void TgImageFile::processFile()
    {
        std::ifstream ifs(this->_path, std::ios::binary);

        if (!ifs)
        {
            throw std::runtime_error(
                "TgImageFile::processFile: failed to open '" +
                this->_path.string() + "'"
            );
        }

        std::array<uint8_t, tgimg_magicLength> magic{};

        if (!ifs.read(reinterpret_cast<char*>(magic.data()), magic.size()))
        {
            throw std::runtime_error(
                "TgImageFile::processFile: failed reading magic"
            );
        }

        if (magic != tgimg_good_magic)
        {
            throw std::runtime_error(
                "TgImageFile::processFile: bad magic on '" +
                this->_path.string() + "'"
            );
        }

        ifs.seekg(0, std::ios::beg);

        if (!ifs.read(reinterpret_cast<char*>(&this->_header),
                       sizeof(this->_header)))
        {
            throw std::runtime_error(
                "TgImageFile::processFile: failed reading header"
            );
        }

        //std::println("{}", this->_header.codeLen);

        this->_data.resize(this->_header.codeLen);

        ifs.seekg(this->_header.codeOffset + sizeof(this->_header), std::ios::beg);

        if (!ifs.read(reinterpret_cast<char*>(this->_data.data()),
                       this->_header.codeLen))
        {
            throw std::runtime_error(
                "TgImageFile::processFile: failed reading code section"
            );
        }
    }

    TgImageFile::TgImageFile(const std::filesystem::path& path) : _path(path) // NOLINT(*-pro-type-member-init)
    {
        this->processFile();
    }

    TgImageHeader TgImageFile::getImageHeader() const
    {
        return this->_header;
    }

    std::vector<std::uint8_t> TgImageFile::getData() const
    {
        return this->_data;
    }

    std::filesystem::path TgImageFile::getPath() const
    {
        return this->_path;
    }
}

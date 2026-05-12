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

#pragma once

#ifndef LIBTGVM_ASSEMBLERDIAGNOSTICERROREXCEPTION_HPP
#define LIBTGVM_ASSEMBLERDIAGNOSTICERROREXCEPTION_HPP

#include <stdexcept>

namespace libtgvm::tgasm
{
    class AssemblerDiagnosticErrorException final : public std::runtime_error
    {
    public:
        explicit AssemblerDiagnosticErrorException(const std::string& message);

        ~AssemblerDiagnosticErrorException() override = default;
    };

} // libtgvm

#endif //LIBTGVM_ASSEMBLERDIAGNOSTICERROREXCEPTION_HPP

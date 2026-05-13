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

#ifndef TGASM_HPP
#define TGASM_HPP

#include <string>
#include <vector>
#include <map>
#include <cstdint>
#include <filesystem>
#include <libtgvm/vm_registers.hpp>
#include <libtgvm/tgasm/AssemblerDiagnosticErrorException.hpp>

namespace libtgvm::tgasm
{

struct Token {
    enum Type {
        IDENTIFIER,
        NUMBER,
        STRING,
        COMMA,
        COLON,
        EQUALS,
        PLUS,
        MINUS,
        ASTERISK,
        SLASH,
        DOT,
        AT,
        NEWLINE,
        END_OF_FILE
    } type;
    std::string value;
    uint64_t num_value;
};

using SymbolMap = std::map<std::string, uint64_t>;

class TGVM_PUB_API_OPEN Assembler
{
public:
    explicit Assembler(bool allowFileUsage = false);

    /**
     * @see libtgvm::tgasm::AssemblerDiagnosticErrorException
     * @param source A string of assembly
     * @param output The assembled bytes
     * @return If the assembly went well
     * @throw libtgvm::tgasm::AssemblerDiagnosticErrorException
     */
    bool assemble(const std::string& source, std::vector<uint8_t>& output);

    [[nodiscard]] SymbolMap getSymbolMap() const;

    [[nodiscard]] std::string mkSymbolFile() const;

    static constexpr std::size_t alignTo23(const std::size_t size)
    {
        return  (((size + 22) / 23) * 23);
    }
    static constexpr std::size_t alignTo23BytesToAlignment(const std::size_t size)
    {
        return alignTo23(size) - size;
    }

private:
    bool allowFileUsage;

    using Opcode = vm::opcode_description_t;

    std::map<std::string, Opcode> mnemonics;
    std::map<std::string, vm::processor_register_opcode_mods> registers;
    SymbolMap symbols;
    std::size_t current_address;
    bool in_pass1 = false;

    std::uint64_t parse_primary(const std::vector<Token>& tokens, std::size_t& i);

    void init_mappings();
    
    // Pass 1: Symbol collection
    bool pass1(const std::vector<Token>& tokens);
    
    // Pass 2: Binary generation
    bool pass2(const std::vector<Token>& tokens, std::vector<uint8_t>& output);

    std::vector<Token> tokenize(const std::string& source);

    uint64_t evaluate_expression(const std::vector<Token>& tokens, size_t& i);

    void process_includes(std::vector<Token>& tokens,
                          const std::filesystem::path& current_dir = std::filesystem::current_path(),
                          std::vector<std::filesystem::path> include_stack = {});
};

} // namespace tgasm

#endif // TGASM_HPP

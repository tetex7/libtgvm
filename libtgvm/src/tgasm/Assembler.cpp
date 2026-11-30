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

#include <libtgvm/tgasm/Assembler.hpp>
#include <sstream>
#include <iostream>
#include <print>
#include <algorithm>
#include <cstring>
#include <fstream>

namespace libtgvm::tgasm {

Assembler::Assembler(bool allowFileUsage) : allowFileUsage(allowFileUsage), current_address(0) {
    init_mappings();
}

void Assembler::init_mappings() {
    // Registers
    for (int i = 0; i <= 14; ++i) registers["r" + std::to_string(i)] = static_cast<libtgvm::vm::processor_register_opcode_mods>(static_cast<int>(libtgvm::vm::processor_register_opcode_mods::R0) + i);
    for (int i = 0; i <= 5; ++i) registers["rt" + std::to_string(i)] = static_cast<libtgvm::vm::processor_register_opcode_mods>(static_cast<int>(libtgvm::vm::processor_register_opcode_mods::RT0) + i);
    for (int i = 0; i <= 5; ++i) registers["a" + std::to_string(i)] = static_cast<libtgvm::vm::processor_register_opcode_mods>(static_cast<int>(libtgvm::vm::processor_register_opcode_mods::A0) + i);
    
    registers["ip"] = libtgvm::vm::processor_register_opcode_mods::IP;
    registers["sbp"] = libtgvm::vm::processor_register_opcode_mods::SBP;
    registers["sep"] = libtgvm::vm::processor_register_opcode_mods::SEP;
    registers["sidxp"] = libtgvm::vm::processor_register_opcode_mods::SIDXP;
    registers["sys"] = libtgvm::vm::processor_register_opcode_mods::SYS;
    registers["cpu_flags"] = libtgvm::vm::processor_register_opcode_mods::CPU_FLAGS;
    registers["lr"] = libtgvm::vm::processor_register_opcode_mods::LR;
    registers["lev"] = libtgvm::vm::processor_register_opcode_mods::LEV;
    registers["schp"] = libtgvm::vm::processor_register_opcode_mods::SCHP;
    registers["ihp"] = libtgvm::vm::processor_register_opcode_mods::IHP;
    registers["klim"] = libtgvm::vm::processor_register_opcode_mods::KLIM;
    registers["privilege_flags"] = libtgvm::vm::processor_register_opcode_mods::PRIVILEGE_FLAGS;
    registers["cev"] = libtgvm::vm::processor_register_opcode_mods::CEV;
    registers["core_id"] = libtgvm::vm::processor_register_opcode_mods::CORE_ID;
    registers["hlev"] = libtgvm::vm::processor_register_opcode_mods::HLEV;
    registers["rb1"] = libtgvm::vm::processor_register_opcode_mods::RB1;

    // Mnemonics (from opcodes.cpp)
    mnemonics["nop"] = {0x4D, 0x00C1};
    mnemonics["jmp"] = {0x01, 0x0041};
    mnemonics["call"] = {0x01, 0x0151};
    mnemonics["ret"] = {0x01, 0x0152};
    mnemonics["endvm"] = {0x00, 0x0000};
    mnemonics["vmctl"] = {1, UINT16_MAX};
    mnemonics["syscall"] = {1, UINT16_MAX-2};
    mnemonics["pfs"] = {1, 440};

    mnemonics["pop"] = {0x64, 0x21};
    mnemonics["push"] = {0x64, 0x20};

    mnemonics["add64"] = {0x64, 0x40};
    mnemonics["sub64"] = {0x64, 0x41};
    mnemonics["mul64"] = {0x64, 0x42};
    mnemonics["div64"] = {0x64, 0x43};

    mnemonics["add"] = {0x64, 0x40};
    mnemonics["sub"] = {0x64, 0x41};
    mnemonics["mul"] = {0x64, 0x42};
    mnemonics["div"] = {0x64, 0x43};
    mnemonics["ld"] = {0x64, 0x2};
    mnemonics["st"] = {0x64, 0x3};

    mnemonics["inc64"] = {0x64,0x200};
    mnemonics["inc"] = {0x64,0x200};


    mnemonics["mov"] = {0x64, 0x488};
    mnemonics["ld64"] = {0x64, 0x2};
    mnemonics["st64"] = {0x64, 0x3};

    mnemonics["ld8"] = {0x8, 0x2};

    //Conditional operations
    mnemonics["cmp"] = {0x1, 0x798};
    mnemonics["jeq"] = {0x01, 0x0042};
    mnemonics["jnq"] = {0x1,0x43};
    mnemonics["calleq"] = {0x1, 0x1151};
    mnemonics["reteq"] =  {0x1, 0x1152};
    mnemonics["callnq"] = {0x1, 0x2151};
    mnemonics["retnq"] =  {0x1, 0x2152};
}

std::vector<Token> Assembler::tokenize(const std::string& source) {
    std::vector<Token> tokens;
    size_t i = 0;
    while (i < source.length()) {
        char c = source[i];
        if (std::isspace(c)) {
            if (c == '\n') tokens.push_back({Token::NEWLINE, "\n", 0});
            i++;
            continue;
        }
        if (c == ';') {
            while (i < source.length() && source[i] != '\n') i++;
            continue;
        }
        if (c == ',') { tokens.push_back({Token::COMMA, ",", 0}); i++; continue; }
        if (c == ':') { tokens.push_back({Token::COLON, ":", 0}); i++; continue; }
        if (c == '=') { tokens.push_back({Token::EQUALS, "=", 0}); i++; continue; }
        if (c == '.') { tokens.push_back({Token::DOT, ".", 0}); i++; continue; }
        if (c == '@') { tokens.push_back({Token::AT, "@", 0}); i++; continue; }
        if (c == '+') { tokens.push_back({Token::PLUS, "+", 0}); i++; continue; }
        if (c == '-') { tokens.push_back({Token::MINUS, "-", 0}); i++; continue; }
        if (c == '*') { tokens.push_back({Token::ASTERISK, "*", 0}); i++; continue; }
        if (c == '/') { tokens.push_back({Token::SLASH, "/", 0}); i++; continue; }

        if (c == '"') {
            std::string s;
            i++;
            while (i < source.length() && source[i] != '"') {
                if (source[i] == '\\' && i + 1 < source.length()) {
                    i++;
                    if (source[i] == 'n') s += '\n';
                    else if (source[i] == 'r') s += '\r';
                    else if (source[i] == 't') s += '\t';
                    else if (source[i] == '0') s += '\0';
                    else s += source[i];
                } else {
                    s += source[i];
                }
                i++;
            }
            if (i < source.length()) i++; // skip closing quote
            tokens.push_back({Token::STRING, s, 0});
            continue;
        }

        // Hex with $ prefix
        if (c == '$') {
            i++;
            std::string s;
            while (i < source.length() && std::isxdigit(source[i])) {
                s += source[i++];
            }
            if (s.empty()) {
                //continue;
                throw AssemblerDiagnosticErrorException("Expected hex digits after '$'");
            }
            tokens.push_back({Token::NUMBER, s, std::stoull(s, nullptr, 16)});
            continue;
        }

        // Binary with % prefix
        if (c == '%') {
            i++;
            std::string s;
            while (i < source.length() && (source[i] == '0' || source[i] == '1')) {
                s += source[i++];
            }
            if (s.empty()) {
                throw AssemblerDiagnosticErrorException("Expected binary digits after '%'");
            }
            tokens.push_back({Token::NUMBER, s, std::stoull(s, nullptr, 2)});
            continue;
        }

        if (std::isdigit(c)) {
            std::string s;
            int base = 10;
            if (c == '0' && i + 1 < source.length()) {
                if (source[i+1] == 'x' || source[i+1] == 'X') {
                    base = 16;
                    i += 2;
                } else if (source[i+1] == 'b' || source[i+1] == 'B') {
                    base = 2;
                    i += 2;
                }
            }
            while (i < source.length() && std::isalnum(source[i])) {
                s += source[i++];
            }

            if (s.empty()) {
                if (base == 16) throw AssemblerDiagnosticErrorException("Expected hex digits after '0x'");
                if (base == 2) throw AssemblerDiagnosticErrorException("Expected binary digits after '0b'");
            }

            if (base == 10 && !s.empty()) {
                if (s.back() == 'h' || s.back() == 'H') {
                    base = 16;
                    std::string hex_part = s.substr(0, s.size() - 1);
                    if (hex_part.empty()) throw AssemblerDiagnosticErrorException("Expected hex digits before 'h' suffix");
                    tokens.push_back({Token::NUMBER, s, std::stoull(hex_part, nullptr, 16)});
                    continue;
                }
                if (s.size() > 1 && (s.back() == 'b' || s.back() == 'B')) {
                    bool all_binary = true;
                    for (size_t j = 0; j < s.size() - 1; ++j) {
                        if (s[j] != '0' && s[j] != '1') {
                            all_binary = false;
                            break;
                        }
                    }
                    if (all_binary) {
                        base = 2;
                        std::string bin_part = s.substr(0, s.size() - 1);
                        tokens.push_back({Token::NUMBER, s, std::stoull(bin_part, nullptr, 2)});
                        continue;
                    }
                }
            }

            try {
                tokens.push_back({Token::NUMBER, s, std::stoull(s, nullptr, base)});
            } catch (const std::exception& e) {
                throw AssemblerDiagnosticErrorException("Invalid number format: " + s);
            }
            continue;
        }

        if (std::isalpha(c) || c == '_') {
            std::string s;
            while (i < source.length() && (std::isalnum(source[i]) || source[i] == '_')) {
                s += source[i++];
            }
            tokens.push_back({Token::IDENTIFIER, s, 0});
            continue;
        }
        i++;
    }
    tokens.push_back({Token::END_OF_FILE, "", 0});
    return tokens;
}

bool Assembler::assemble(const std::string& source, std::vector<uint8_t>& output) {
    std::vector<Token> tokens = tokenize(source);
    if (allowFileUsage)
        process_includes(tokens);

    symbols.clear();
    in_pass1 = true;
    if (!pass1(tokens)) return false;
    // Second pass to resolve forward references in EQU and directives
    current_address = 0;
    if (!pass1(tokens)) return false;

    in_pass1 = false;
    current_address = 0;
    return pass2(tokens, output);
}

SymbolMap Assembler::getSymbolMap() const
{
    return symbols;
}

std::string Assembler::mkSymbolFile() const
{
    std::string s;
    for (const auto& [name, value] : symbols)
    {
        s.append(std::format("{} = 0x{:X}\n", name, value));
    }
    return s;
}

std::uint64_t Assembler::parse_primary(const std::vector<Token>& tokens, std::size_t& i)
{
    if (i >= tokens.size()) throw AssemblerDiagnosticErrorException("Unexpected end of expression");

    if (tokens[i].type == Token::MINUS) {
        i++;
        return -parse_primary(tokens, i);
    }
    if (tokens[i].type == Token::PLUS) {
        i++;
        return parse_primary(tokens, i);
    }

    const Token& t = tokens[i];
    if (t.type == Token::NUMBER) {
        i++;
        return t.num_value;
    } else if (t.type == Token::IDENTIFIER) {
        if (symbols.count(t.value)) {
            i++;
            return symbols[t.value];
        } else if (t.value == "$") {
            i++;
            return current_address;
        } else if (in_pass1) {
            i++;
            return 0;
        } else {
            throw AssemblerDiagnosticErrorException("Undefined symbol: " + t.value);
        }
    } else if (t.type == Token::DOT || t.type == Token::AT) {
        i++;
        return current_address;
    } else {
        throw AssemblerDiagnosticErrorException("Expected number or symbol in expression, got " + t.value);
    }
}

uint64_t Assembler::evaluate_expression(const std::vector<Token>& tokens, size_t& i) {

    auto parse_mul_div = [&]() -> uint64_t {
        uint64_t left = parse_primary(tokens, i);
        while (i < tokens.size()) {
            if (tokens[i].type == Token::ASTERISK) {
                i++;
                left *= parse_primary(tokens, i);
            } else if (tokens[i].type == Token::SLASH) {
                i++;
                uint64_t right = parse_primary(tokens, i);
                if (right == 0) throw AssemblerDiagnosticErrorException("Division by zero");
                left /= right;
            } else {
                break;
            }
        }
        return left;
    };

    uint64_t left = parse_mul_div();
    while (i < tokens.size()) {
        if (tokens[i].type == Token::PLUS) {
            i++;
            left += parse_mul_div();
        } else if (tokens[i].type == Token::MINUS) {
            i++;
            left -= parse_mul_div();
        } else {
            break;
        }
    }
    return left;
}

void Assembler::process_includes(std::vector<Token>& tokens, const std::filesystem::path& current_dir,
                                 std::vector<std::filesystem::path> include_stack) {
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i].type == Token::DOT && i + 1 < tokens.size() && tokens[i+1].type == Token::IDENTIFIER && tokens[i+1].value == "include") {
            if (i + 2 < tokens.size() && tokens[i+2].type == Token::STRING) {
                std::filesystem::path inc_path = tokens[i+2].value;
                if (inc_path.is_relative()) {
                    inc_path = current_dir / inc_path;
                }

                // Check for circular include
                for (const auto& p : include_stack) {
                    if (std::filesystem::exists(inc_path) && std::filesystem::equivalent(p, inc_path)) {
                        throw AssemblerDiagnosticErrorException("Circular include detected: " + inc_path.string());
                    }
                }

                std::ifstream is(inc_path);
                if (!is.is_open()) {
                    throw AssemblerDiagnosticErrorException("Failed to open include file: " + inc_path.string() + " (from " + current_dir.string() + ")");
                }

                std::string source((std::istreambuf_iterator<char>(is)), std::istreambuf_iterator<char>());
                is.close();

                std::vector<Token> inc_tokens = tokenize(source);
                if (!inc_tokens.empty() && inc_tokens.back().type == Token::END_OF_FILE) {
                    inc_tokens.pop_back();
                }

                include_stack.push_back(inc_path);
                process_includes(inc_tokens, inc_path.parent_path(), include_stack);

                include_stack.pop_back();

                size_t tokens_to_remove = 3;
                if (i + 3 < tokens.size() && tokens[i+3].type == Token::NEWLINE) {
                    tokens_to_remove = 4;
                }

                tokens.erase(tokens.begin() + i, tokens.begin() + i + tokens_to_remove);
                tokens.insert(tokens.begin() + i, inc_tokens.begin(), inc_tokens.end());

                if (!inc_tokens.empty()) {
                    i += inc_tokens.size() - 1;
                } else {
                    i--; // Re-process current index since we removed tokens
                }
            } else {
                throw AssemblerDiagnosticErrorException("Expected filename string after .include");
            }
        }
    }
}

bool Assembler::pass1(const std::vector<Token>& tokens) {
    size_t i = 0;
    current_address = 0;
    while (i < tokens.size()) {
        const Token& t = tokens[i];
        if (t.type == Token::IDENTIFIER) {
            if (i + 1 < tokens.size() && tokens[i+1].type == Token::COLON) {
                symbols[t.value] = current_address;
                i += 2;
                continue;
            }
            if (i + 1 < tokens.size() && tokens[i+1].type == Token::EQUALS) {
                i += 2;
                if (i < tokens.size()) {
                    symbols[t.value] = evaluate_expression(tokens, i);
                }
                continue;
            }
            if (mnemonics.count(t.value)) {
                current_address += 23;
                while (i < tokens.size() && tokens[i].type != Token::NEWLINE && tokens[i].type != Token::END_OF_FILE) i++;
                continue;
            }
        } else if (t.type == Token::DOT) {
            i++;
            if (i < tokens.size() && tokens[i].type == Token::IDENTIFIER) {
                std::string directive = tokens[i].value;
                if (directive == "org") {
                    i++;
                    current_address = evaluate_expression(tokens, i);
                } else if (directive == "string" || directive == "ascii") {
                    bool null_terminated = (directive == "string");
                    i++;
                    if (i < tokens.size() && tokens[i].type == Token::STRING) {
                        current_address += tokens[i].value.length();
                        if (null_terminated) current_address += 1;
                        i++;
                    } else {
                        throw AssemblerDiagnosticErrorException("Expected string literal after ." + directive);
                    }
                }
                else if (directive == "align23")
                {
                    i++;
                    current_address += alignTo23BytesToAlignment(current_address);
                }
                else if (directive == "byte" || directive == "db")
                {
                    i++;
                    evaluate_expression(tokens, i);
                    current_address++;
                }
                else if (directive == "wword" || directive == "working_word" || directive == "vm_word" || directive == "qword" || directive == "pointer")
                {
                    i++;
                    evaluate_expression(tokens, i);
                    current_address+=sizeof(vm::working_word_t);
                }
                else if (directive == "null_pointer")
                {
                    i++;
                    current_address+=sizeof(vm::working_word_t);
                }
                else if (directive == "zero" || directive == "skip") {
                    i++;
                    current_address += evaluate_expression(tokens, i);
                }
                else
                {
                    throw AssemblerDiagnosticErrorException("Unknown directive ." + directive);
                }
            }
            continue;
        }
        i++;
    }
    return true;
}

bool Assembler::pass2(const std::vector<Token>& tokens, std::vector<uint8_t>& output) {
    size_t i = 0;
    current_address = 0;
    while (i < tokens.size()) {
        const Token& t = tokens[i];
        if (t.type == Token::IDENTIFIER) {
            if (i + 1 < tokens.size() && tokens[i+1].type == Token::COLON) {
                i += 2;
                continue;
            }
            if (i + 1 < tokens.size() && tokens[i+1].type == Token::EQUALS) {
                i += 2;
                while (i < tokens.size() && tokens[i].type != Token::NEWLINE && tokens[i].type != Token::END_OF_FILE) i++;
                continue;
            }
            if (mnemonics.count(t.value)) {
                Opcode op = mnemonics[t.value];
                uint8_t reg0 = 0xFF, reg1 = 0xFF, reg2 = 0xFF, reg3 = 0xFF;
                vm::working_word_t imm0 = 0, imm1 = 0;
                
                std::string mnemonic = t.value;
                i++;
                
                // Very simple operand parser
                int arg_idx = 0;
                int imm_idx = 0;
                while (i < tokens.size() && tokens[i].type != Token::NEWLINE && tokens[i].type != Token::END_OF_FILE) {
                    if (tokens[i].type == Token::COMMA) {
                        i++;
                        continue;
                    }

                    const Token& arg = tokens[i];
                    if (arg.type == Token::IDENTIFIER && registers.count(arg.value)) {
                        uint8_t reg_val = static_cast<uint8_t>(registers[arg.value]);
                        if (arg_idx == 0) reg0 = reg_val;
                        else if (arg_idx == 1) reg1 = reg_val;
                        else if (arg_idx == 2) reg2 = reg_val;
                        else if (arg_idx == 3) reg3 = reg_val;
                        i++;
                    } else {
                        uint64_t val = evaluate_expression(tokens, i);
                        uint8_t imm_mod = static_cast<uint8_t>(vm::processor_register_opcode_mods::IMM);
                        if (arg_idx == 0) reg0 = imm_mod;
                        else if (arg_idx == 1) reg1 = imm_mod;
                        else if (arg_idx == 2) reg2 = imm_mod;
                        else if (arg_idx == 3) reg3 = imm_mod;

                        if (imm_idx == 0) imm0 = val;
                        else if (imm_idx == 1) imm1 = val;
                        imm_idx++;
                    }
                    arg_idx++;
                }

                if (op.opcode == 0 && op.prefix == 0)
                {
                    reg0 = 0;
                    reg1 = 0;
                    reg2 = 0;
                    reg3 = 0;
                }
                
                // Write 23 bytes
                output.push_back(op.prefix);
                output.push_back(op.opcode & 0xFF);
                output.push_back((op.opcode >> 8) & 0xFF);
                output.push_back(reg0);
                output.push_back(reg1);
                output.push_back(reg2);
                output.push_back(reg3);
                for (int b = 0; b < 8; ++b) output.push_back((imm0 >> (b * 8)) & 0xFF);
                for (int b = 0; b < 8; ++b) output.push_back((imm1 >> (b * 8)) & 0xFF);
                
                current_address += 23;
                continue;
            }
        } else if (t.type == Token::DOT) { // Actual-Directive parsing
            i++;
            if (i < tokens.size() && tokens[i].type == Token::IDENTIFIER) {
                std::string directive = tokens[i].value;
                if (directive == "org") {
                    i++;
                    uint64_t target = evaluate_expression(tokens, i);
                    if (target < current_address) {
                        throw AssemblerDiagnosticErrorException("Cannot move .org backwards");
                    }
                    while (current_address < target) {
                        output.push_back(0);
                        current_address++;
                    }
                }
                else if (directive == "align23")
                {
                    i++;
                    uint64_t count = alignTo23BytesToAlignment(current_address);
                    for (uint64_t z = 0; z < count; ++z) {
                        output.push_back(0);
                        current_address++;
                    }
                }
                else if (directive == "string" || directive == "ascii")
                {
                    bool null_terminated = (directive == "string");
                    i++;
                    if (i < tokens.size() && tokens[i].type == Token::STRING) {
                        for (char c : tokens[i].value) {
                            output.push_back(static_cast<uint8_t>(c));
                        }
                        if (null_terminated) {
                            output.push_back(0);
                            current_address += tokens[i].value.length() + 1;
                        } else {
                            current_address += tokens[i].value.length();
                        }
                        i++;
                    } else {
                        throw AssemblerDiagnosticErrorException("Expected string literal after ." + directive);
                    }
                }
                else if (directive == "byte" || directive == "db")
                {
                    i++;
                    uint64_t val = evaluate_expression(tokens, i);
                    if (val > UINT8_MAX)
                    {
                        throw AssemblerDiagnosticErrorException("Byte value out of range: " + std::to_string(val));
                    }
                    output.push_back(static_cast<uint8_t>(val));
                    current_address++;
                }
                else if (directive == "wword" || directive == "working_word" || directive == "vm_word" || directive == "qword" || directive == "pointer")
                {
                    i++;
                    vm::working_word_t val = evaluate_expression(tokens, i);
                    if (val > UINT64_MAX)
                    {
                        throw AssemblerDiagnosticErrorException("working word value out of range: " + std::to_string(val));
                    }
                    for (int b = 0; b < 8; ++b) output.push_back((val >> (b * 8)) & 0xFF);
                    current_address+=sizeof(vm::working_word_t);
                }
                else if (directive == "null_pointer")
                {
                    i++;
                    vm::working_word_t val = UINT64_MAX;
                    if (val > UINT64_MAX)
                    {
                        throw AssemblerDiagnosticErrorException("working word value out of range: " + std::to_string(val));
                    }
                    for (int b = 0; b < 8; ++b) output.push_back((val >> (b * 8)) & 0xFF);
                    current_address+=sizeof(vm::working_word_t);
                }
                else if (directive == "zero" || directive == "skip")
                {
                    i++;
                    uint64_t count = evaluate_expression(tokens, i);
                    for (uint64_t z = 0; z < count; ++z) {
                        output.push_back(0);
                        current_address++;
                    }
                }
                else
                {
                    throw AssemblerDiagnosticErrorException("Unknown directive '." + directive + "'");
                }
            }
            continue;
        }
        i++;
    }
    return true;
}

} // namespace tgasm

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "libtgvm/tgasm/Assembler.hpp"
#include "libtgvm/vm/VirtualMemory.hpp"

#include "libtgvm/tgasm/tgimgTypes.hpp"

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <input.tgasm> <output.tgrom>" << std::endl;
        return 1;
    }

    std::string input_file = argv[1];
    std::string output_file = argv[2];

    std::ifstream is(input_file);
    if (!is.is_open()) {
        std::cerr << "Failed to open input file: " << input_file << std::endl;
        return 1;
    }

    std::string source((std::istreambuf_iterator<char>(is)), std::istreambuf_iterator<char>());
    is.close();

    libtgvm::tgasm::Assembler assembler = libtgvm::tgasm::Assembler(true);
    std::vector<uint8_t> output;

    try
    {
        if (!assembler.assemble(source, output)) {
            std::cerr << "Assembly failed." << std::endl;
            return 1;
        }
    }
    catch (libtgvm::tgasm::AssemblerDiagnosticErrorException& error)
    {
        std::cerr << error.what() << "\n\nNo binary emitted" << std::endl;
        return 1;
    }

    constexpr std::size_t offset = (((sizeof(libtgvm::tgasm::TgImageHeader) + 22) / 23) * 23) - sizeof(libtgvm::tgasm::TgImageHeader);

    std::ofstream os(output_file, std::ios::binary);
    if (!os.is_open()) {
        std::cerr << "Failed to open output file: " << output_file << std::endl;
        return 1;
    }

    libtgvm::tgasm::TgImageHeader header = {
        {'\x7F', 'T', 'G', 'I', 'M', 'G'},
        libtgvm::vm::VirtualMemory::vm_endian,
        11,
        0,
        false,
        output.size(),
        offset
    };

    os.write(reinterpret_cast<const char*>(&header), sizeof(libtgvm::tgasm::TgImageHeader));
    os.seekp(offset+sizeof(header), std::ios::beg);
    os.write(reinterpret_cast<const char*>(output.data()), output.size());
    os.close();

    std::cout << "Successfully assembled " << input_file << " to " << output_file << " (" << output.size() << " bytes)" << std::endl;

    return 0;
}

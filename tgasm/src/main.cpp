#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include <boost/program_options.hpp>

#include "libtgvm/tgasm/Assembler.hpp"
#include "libtgvm/vm/VirtualMemory.hpp"

#include "libtgvm/tgasm/tgimgTypes.hpp"
#include <boost/process/v1.hpp>

namespace po = boost::program_options;


std::string run_cpp(
    const std::string& input,
    const std::vector<std::string>& extra_args = {}
)
{
    namespace bp = boost::process::v1;

    bp::ipstream out;
    bp::ipstream err;
    bp::opstream in;

    std::vector<std::string> args = {
        "-P",
        "-undef",
        "-nostdinc",
        "-",
        "-"
    };

    args.insert(args.end(), extra_args.begin(), extra_args.end());

    bp::child c(
        "/bin/cpp",
        bp::args(args),
        bp::std_in < in,
        bp::std_out > out,
        bp::std_err > err
    );

    in << input << std::flush;
    in.pipe().close();

    std::string result;
    std::string line;

    while (std::getline(out, line))
        result += line + '\n';

    std::string errors;
    while (std::getline(err, line))
        errors += line + '\n';

    c.wait();

    if (c.exit_code() != 0 || !errors.empty())
    {
        throw std::runtime_error(
            "cpp preprocessing failed:\n" + errors
        );
    }

    return result;
}

int main(int argc, char** argv) {
    std::string input_file;
    std::string output_file;

    std::vector<std::string> cpp_args;

    bool use_cpp = false;
    bool cpp_stop = false;


    // -------------------------
    // Define CLI options
    // -------------------------
    po::options_description desc("TGVM Assembler Options");
    desc.add_options()
        ("help,h", "Show help message")
        ("input,i", po::value<std::string>(&input_file)->required(), "Input .tgasm file")
        ("output,o", po::value<std::string>(&output_file)->required(), "Output .tgrom file")
        ("use-cpp,p", "Use GNU C preprocessor")
        ("cpp-arg", po::value<std::vector<std::string>>(&cpp_args)->multitoken(), "Additional argument passed to cpp")
        ("cpp-stop", "Stops after process");

    // Optional positional args: assembler input.tgasm output.tgrom
    po::positional_options_description pos;
    pos.add("input", 1);
    pos.add("output", 1);

    po::variables_map vm;

    try {
        po::store(
            po::command_line_parser(argc, argv)
                .options(desc)
                .positional(pos)
                .run(),
            vm
        );

        if (vm.count("help")) {
            std::cout << "Usage: " << argv[0] << " <input.tgasm> <output.tgrom>" << "\n";
            std::cout << desc << "\n";
            return 0;
        }

        po::notify(vm); // triggers required() checks

    } catch (const std::exception& e) {
        std::cerr << "Argument error: " << e.what() << "\n\n";
        std::cerr << desc << std::endl;
        return 1;
    }

    use_cpp = vm.contains("use-cpp");
    cpp_stop = vm.contains("cpp-stop");

    // -------------------------
    // Read input file
    // -------------------------
    std::ifstream is(input_file);
    if (!is.is_open()) {
        std::cerr << "Failed to open input file: " << input_file << std::endl;
        return 1;
    }

    std::string source((std::istreambuf_iterator<char>(is)),
                        std::istreambuf_iterator<char>());


    if (use_cpp)
    {
        source = run_cpp(source, cpp_args);
        if (cpp_stop)
        {
            std::println("{}", source);
            return 0;
        }
    }

    // -------------------------
    // Assemble
    // -------------------------
    libtgvm::tgasm::Assembler assembler(true);
    std::vector<uint8_t> output;

    try {
        if (!assembler.assemble(source, output)) {
            std::cerr << "Assembly failed." << std::endl;
            return 1;
        }
    } catch (libtgvm::tgasm::AssemblerDiagnosticErrorException& error) {
        std::cerr << error.what() << "\n\nNo binary emitted" << std::endl;
        return 1;
    }

    // -------------------------
    // Write output binary
    // -------------------------
    constexpr std::size_t offset =
        libtgvm::tgasm::Assembler::alignTo23BytesToAlignment(
            sizeof(libtgvm::tgasm::TgImageHeader)
        );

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

    os.write(reinterpret_cast<const char*>(&header), sizeof(header));
    os.seekp(offset + sizeof(header), std::ios::beg);
    os.write(reinterpret_cast<const char*>(output.data()), output.size());
    os.close();

    // -------------------------
    // Symbol file
    // -------------------------
    std::string sym = assembler.mkSymbolFile();

    std::ofstream os_sym(output_file + ".tgsym", std::ios::binary);
    if (!os_sym.is_open()) {
        std::cerr << "Failed to open symbol output file: " << output_file << std::endl;
        return 1;
    }

    os_sym.write(sym.c_str(), sym.size());
    os_sym.close();

    std::cout << "Successfully assembled "
              << input_file << " to " << output_file
              << " (" << output.size() << " bytes)\n";

    return 0;
}

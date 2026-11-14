#include "i8080.h"
#include "io_devices.h"
#include "memory.h"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

namespace {

const char* const diagnostic_path = "cpu_test/cpudiag.bin";
const uint16_t diagnostic_load_address = 0x0100;
const uint16_t cpm_bdos_address = 0x0005;
const uint64_t instruction_limit = 10000000;

bool HandleBdosCall(CPU_8080& cpu, std::string& output)
{
    switch (cpu.Get_c()) {
    case 2:
        output.push_back(static_cast<char>(cpu.Get_e()));
        break;
    case 9: {
        uint32_t address =
            (static_cast<uint32_t>(cpu.Get_d()) << 8) | cpu.Get_e();
        bool terminated = false;
        while (address < 0x4000) {
            const char character =
                static_cast<char>(cpu.ReadMemoryAt(static_cast<uint16_t>(address++)));
            if (character == '$') {
                terminated = true;
                break;
            }
            output.push_back(character);
        }
        if (!terminated) {
            std::cerr << "CP/M BDOS function 9 string is not terminated in memory.\n";
            return false;
        }
        break;
    }
    default:
        std::cerr << "Unsupported CP/M BDOS function: "
                  << static_cast<unsigned int>(cpu.Get_c()) << '\n';
        return false;
    }

    cpu.ExecuteInstruction(0xc9);
    return true;
}

bool LoadDiagnostic(CPU_8080& cpu)
{
    std::ifstream file(diagnostic_path, std::ios::binary);
    if (!file) {
        std::cerr << "Unable to open diagnostic ROM: " << diagnostic_path << '\n';
        return false;
    }

    const std::vector<char> image(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>());
    if (file.bad()) {
        std::cerr << "Failed while reading diagnostic ROM: " << diagnostic_path << '\n';
        return false;
    }

    if (image.empty() || image.size() > 0x4000 - diagnostic_load_address) {
        std::cerr << "Diagnostic ROM is empty or too large to load.\n";
        return false;
    }

    for (std::size_t offset = 0; offset < image.size(); ++offset) {
        cpu.WriteMemoryAt(
            static_cast<uint16_t>(diagnostic_load_address + offset),
            static_cast<uint8_t>(image[offset]));
    }
    cpu.Set_pc(diagnostic_load_address);
    return true;
}

} // namespace

int main()
{
    CPU_8080 cpu;
    Io_devices devices;
    Memory memory;
    memory.Initialize();
    cpu.Connect(&devices, &memory);
    cpu.Initialize();

    if (!LoadDiagnostic(cpu)) {
        return 1;
    }

    std::string output;
    while (cpu.Running() &&
           static_cast<uint64_t>(cpu.instructions_executed) < instruction_limit) {
        if (cpu.Get_pc() == 0) {
            std::cout << output;
            if (output.find("CPU IS OPERATIONAL") != std::string::npos) {
                return 0;
            }
            if (output.find("CPU HAS FAILED") != std::string::npos) {
                return 1;
            }
            std::cerr << "CPU diagnostic exited without reporting success.\n";
            return 1;
        }
        if (cpu.Get_pc() == cpm_bdos_address) {
            if (!HandleBdosCall(cpu, output)) {
                std::cout << output;
                return 1;
            }
        } else {
            cpu.RegularInstruction();
        }
    }

    std::cout << output;
    if (!cpu.Running()) {
        std::cerr << "CPU halted before the diagnostic completed.\n";
    } else {
        std::cerr << "CPU diagnostic exceeded the instruction limit.\n";
    }
    return 1;
}

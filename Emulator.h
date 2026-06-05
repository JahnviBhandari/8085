#ifndef EMULATOR_H
#define EMULATOR_H

#include "CPU.h"
#include "Memory.h"
#include "Instruction.h"

#include <vector>
#include <string>
#include <cstdint>
#include "Program.h"
class Emulator
{
public:

    // Core Components
    CPU cpu;
    Memory memory;

    // Register Mapper
    uint8_t* getRegister(const std::string& reg);

    // Register Pair Helpers
    uint16_t getHL();
    uint16_t getBC();
    uint16_t getDE();

    void setHL(uint16_t value);
    void setBC(uint16_t value);
    void setDE(uint16_t value);

    // Flag Handling
    void updateFlags(uint8_t result);

    // Instruction Executor
    void execute(const Program& prog);
};

#endif

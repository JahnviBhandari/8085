#ifndef MEMORY_H
#define MEMORY_H

#include <vector>
using namespace std;
#include <cstdint>

class Memory{
public:
    vector<uint8_t>ram;
    Memory();
    uint8_t read(uint16_t address);
    void write(uint16_t address, uint8_t value);
};

#endif // MEMORY_H

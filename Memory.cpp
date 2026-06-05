#include "Memory.h"

Memory::Memory(){
    ram.resize(65536,0);
}
uint8_t Memory::read(uint16_t address){
    return ram[address];
}
void Memory::write(uint16_t address, uint8_t value){
    ram[address]=value;
}

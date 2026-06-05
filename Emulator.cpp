#include "Emulator.h"

#include <cstdlib>

using namespace std;

uint8_t* Emulator::getRegister(const string& reg)
{
    if(reg == "A") return &cpu.A;
    if(reg == "B") return &cpu.B;
    if(reg == "C") return &cpu.C;
    if(reg == "D") return &cpu.D;
    if(reg == "E") return &cpu.E;
    if(reg == "H") return &cpu.H;
    if(reg == "L") return &cpu.L;

    return nullptr;
}

uint16_t Emulator::getHL()
{
    return (cpu.H << 8) | cpu.L;
}

uint16_t Emulator::getBC()
{
    return (cpu.B << 8) | cpu.C;
}

uint16_t Emulator::getDE()
{
    return (cpu.D << 8) | cpu.E;
}

void Emulator::setHL(uint16_t value)
{
    cpu.H = value >> 8;
    cpu.L = value & 0xFF;
}

void Emulator::setBC(uint16_t value)
{
    cpu.B = value >> 8;
    cpu.C = value & 0xFF;
}

void Emulator::setDE(uint16_t value)
{
    cpu.D = value >> 8;
    cpu.E = value & 0xFF;
}

void Emulator::updateFlags(uint8_t result)
{
    // Zero Flag
    cpu.Z = (result == 0);

    // Sign Flag
    cpu.S = ((result & 0x80) != 0);

    // Parity Flag
    int count = 0;

    for(int i = 0; i < 8; i++)
    {
        if(result & (1 << i))
            count++;
    }

    cpu.P = (count % 2 == 0);
}

void Emulator::execute(const Program& prog)
{
    int pc = 0;

    while(pc < prog.instructions.size())
    {
        const Instruction& ins =
            prog.instructions[pc];

        // MVI
        if(ins.opcode == "MVI")
        {
            uint8_t* dest = getRegister(ins.op1);

            if(dest && !ins.op2.empty())
            {
                *dest = stoi(ins.op2, nullptr, 16);
            }
        }

        // MOV
        else if(ins.opcode == "MOV")
        {
            uint8_t* dest = getRegister(ins.op1);
            uint8_t* src  = getRegister(ins.op2);

            if(dest && src)
            {
                *dest = *src;
            }
        }

        // STA
        else if(ins.opcode == "STA")
        {
            if(!ins.op1.empty())
            {
                int address =
                    stoi(ins.op1, nullptr, 16);

                memory.write(address, cpu.A);
            }
        }

        // LDA
        else if(ins.opcode == "LDA")
        {
            if(!ins.op1.empty())
            {
                int address =
                    stoi(ins.op1, nullptr, 16);

                cpu.A =
                    memory.read(address);
            }
        }

        // ADD
        else if(ins.opcode == "ADD")
        {
            uint8_t* src =
                getRegister(ins.op1);

            if(src)
            {
                int result = cpu.A + *src;

                cpu.CY = (result > 255);

                cpu.A = result & 0xFF;

                updateFlags(cpu.A);
            }
        }

        // ADI
        else if(ins.opcode == "ADI")
        {
            if(!ins.op1.empty())
            {
                int value =
                    stoi(ins.op1,nullptr,16);

                int result =
                    cpu.A + value;

                cpu.CY = (result > 255);

                cpu.A = result & 0xFF;

                updateFlags(cpu.A);
            }
        }

        // SUB
        else if(ins.opcode == "SUB")
        {
            uint8_t* src =
                getRegister(ins.op1);

            if(src)
            {
                int result =
                    cpu.A - *src;

                cpu.CY = (result < 0);

                cpu.A = result & 0xFF;

                updateFlags(cpu.A);
            }
        }

        // SUI
        else if(ins.opcode == "SUI")
        {
            if(!ins.op1.empty())
            {
                int value =
                    stoi(ins.op1,nullptr,16);

                int result =
                    cpu.A - value;

                cpu.CY = (result < 0);

                cpu.A = result & 0xFF;

                updateFlags(cpu.A);
            }
        }

        // INR
        else if(ins.opcode == "INR")
        {
            uint8_t* reg =
                getRegister(ins.op1);

            if(reg)
            {
                (*reg)++;

                updateFlags(*reg);
            }
        }

        // DCR
        else if(ins.opcode == "DCR")
        {
            uint8_t* reg =
                getRegister(ins.op1);

            if(reg)
            {
                (*reg)--;

                updateFlags(*reg);
            }
        }

        // LXI
        else if(ins.opcode == "LXI")
        {
            if(ins.op2.empty())
            {
                pc++;
                continue;
            }

            uint16_t value =
                stoi(ins.op2,nullptr,16);

            if(ins.op1 == "H")
            {
                setHL(value);
            }
            else if(ins.op1 == "B")
            {
                setBC(value);
            }
            else if(ins.op1 == "D")
            {
                setDE(value);
            }
        }

        // INX
        else if(ins.opcode == "INX")
        {
            if(ins.op1 == "H")
            {
                uint16_t hl = getHL();

                hl++;

                setHL(hl);
            }
        }

        // DCX
        else if(ins.opcode == "DCX")
        {
            if(ins.op1 == "H")
            {
                uint16_t hl = getHL();

                hl--;

                setHL(hl);
            }
        }

        // DAD
        else if(ins.opcode == "DAD")
        {
            uint16_t hl = getHL();

            if(ins.op1 == "B")
            {
                hl += getBC();
            }
            else if(ins.op1 == "D")
            {
                hl += getDE();
            }
            else if(ins.op1 == "H")
            {
                hl += getHL();
            }

            setHL(hl);
        }

        // CMP
        else if(ins.opcode == "CMP")
        {
            uint8_t* src =
                getRegister(ins.op1);

            if(src)
            {
                uint8_t result =
                    cpu.A - *src;

                updateFlags(result);
            }
        }

        // CMA
        else if(ins.opcode == "CMA")
        {
            cpu.A = ~cpu.A;

            updateFlags(cpu.A);
        }

        // JMP
        else if(ins.opcode == "JMP")
        {
            auto it =
                prog.labels.find(ins.op1);

            if(it != prog.labels.end())
            {
                pc = it->second;
                continue;
            }
        }

        // JZ
        else if(ins.opcode == "JZ")
        {
            if(cpu.Z)
            {
                auto it =
                    prog.labels.find(ins.op1);

                if(it != prog.labels.end())
                {
                    pc = it->second;
                    continue;
                }
            }
        }

        // JNZ
        else if(ins.opcode == "JNZ")
        {
            if(!cpu.Z)
            {
                auto it =
                    prog.labels.find(ins.op1);

                if(it != prog.labels.end())
                {
                    pc = it->second;
                    continue;
                }
            }
        }

        // JC
        else if(ins.opcode == "JC")
        {
            if(cpu.CY)
            {
                auto it =
                    prog.labels.find(ins.op1);

                if(it != prog.labels.end())
                {
                    pc = it->second;
                    continue;
                }
            }
        }

        // JNC
        else if(ins.opcode == "JNC")
        {
            if(!cpu.CY)
            {
                auto it =
                    prog.labels.find(ins.op1);

                if(it != prog.labels.end())
                {
                    pc = it->second;
                    continue;
                }
            }
        }

        pc++;
    }
}

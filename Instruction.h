#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <string>
using namespace std;
struct Instruction
{
    string opcode;
    string op1;
    string op2;
    string label;
};

#endif

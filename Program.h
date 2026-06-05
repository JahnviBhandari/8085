#ifndef PROGRAM_H
#define PROGRAM_H

#include "Instruction.h"
#include <vector>
#include <unordered_map>
using namespace std;
struct Program
{
    vector<Instruction> instructions;
    unordered_map<std::string,int> labels;
};

#endif

#include "Parser.h"

#include <sstream>
#include <algorithm>
using namespace std;

Program Parser::parseProgram(
    const string& text)
{
    Program prog;
    stringstream ss(text);
    string line;
    int instructionIndex = 0;
    while(getline(ss,line))
    {
        if(line.empty())continue;
        if(line.back() == ':'){
            string label =
                line.substr(0,line.size()-1);
            prog.labels[label] =
                instructionIndex;
            continue;
        }
        replace(line.begin(),line.end(),',',' ');
        stringstream lineStream(line);
        Instruction ins;
        lineStream >> ins.opcode;
        lineStream >> ins.op1;
        lineStream >> ins.op2;
        prog.instructions.push_back(ins);
        instructionIndex++;
    }
    return prog;
}

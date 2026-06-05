#ifndef PARSER_H
#define PARSER_H

#include "Program.h"
#include <string>
using namespace std;
class Parser
{
public:
    Program parseProgram(const string& text);
};

#endif

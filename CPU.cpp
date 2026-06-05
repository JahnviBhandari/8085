#include "CPU.h"

CPU::CPU(){
    reset();
}
void CPU::reset(){
    A=B=C=D=E=H=L=0;
    Z=false;
    S=false;
    P=false;
    AC=false;
    CY=false;
    PC=0;
}

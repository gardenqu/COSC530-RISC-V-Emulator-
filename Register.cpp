#include "Register.h"
#include <cstdint>
#include <iostream>
#include "Constants.h"

Register::Register()
{
    R.fill(0);
}

uint32_t Register::readFromRegister(uint32_t index)
{
    if (index >= NUM_REGS) {
        std::cerr << "Register index " << index << " out of range\n";
        return 0;  
    }
    if (index == 0) return 0;
    return R[index];
}


void Register::writeToRegister(uint32_t index, uint32_t value)
{
    if (index >= NUM_REGS) {
        std::cerr << "Register index " << index << " out of range\n";
        return;
    }
    if (index == 0) return; // x0 is always zero

    R[index] = value;
    
}

uint32_t Register::getSP()
{
    return readFromRegister(SP_REG);
}

void Register::setSP(uint32_t value)
{
    writeToRegister(SP_REG, value);
}





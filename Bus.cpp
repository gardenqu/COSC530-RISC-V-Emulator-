#include "Bus.h"

Bus::Bus(DRAM& memRef): mem(memRef)
{
}

uint32_t Bus::loadFromMem(uint32_t addr, uint8_t size)
{
	return mem.load(addr,size);
}

void Bus::storeInMem(uint32_t addr, uint8_t size, uint32_t val)
{
	mem.store(addr, size, val);
}



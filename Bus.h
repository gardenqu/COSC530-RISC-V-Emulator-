/**
 * @class Bus
 * @brief Acts as an interface between the CPU and DRAM memory.
 *
 * The Bus class provides memory access functions (load and store)
 * that abstract away direct access to the DRAM since Memory is not in the CPU. It allows the CPU
 * to read from and write to memory using specific data sizes.
 */


#pragma once
#include "DRAM.h"


class Bus {
public:
    /**
     * @brief Constructs a Bus and binds it to the provided DRAM memory.
     *
     * @param memRef Reference to the DRAM memory object.
     */
    Bus(DRAM& memRef);

    /**
     * @brief Loads data of a specified size from memory.
     *
     * Supports 8, 16, and 32 bit loads.
     *
     * @param addr Memory address to read from.
     * @param size Size of data to load in bits (8,16,32).
     * @return The loaded data as an 8 bit value
     */
    uint32_t loadFromMem(uint32_t addr, uint8_t size);

    /**
     * @brief Stores data of a specified size into memory.
     *
     * Supports 8,16, and 32 bit stores.
     *
     * @param addr Memory address to write to.
     * @param size Size of data to store in bits (8,16,32).
     * @param val The value to store.
     */
    void storeInMem(uint32_t addr, uint8_t size, uint32_t val);

private:
   
    DRAM& mem;
};

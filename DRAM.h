/**
 * @class DRAM
 * @brief Simulates a block of DRAM memory with byte, half-word, and word load/store operations.
 *
 * Provides 1 MiB of memory initialized to zero and supports reading and writing
 * data of sizes 8, 16, and 32 bits at specified memory addresses.
 */

#pragma once
#include <cstdint>
#include <vector>

class DRAM {
public:

    /**
     * @brief Constructs the DRAM memory block, initializes all bytes to zero.
     */
    DRAM();

    /**
     * @brief Loads data of specified size from a given memory address.
     *
     * Supports 8, 16, and 32 bit load sizes.
     *
     * @param size Number of bits to load (8,16,32).
     * @param addr Memory address to read from.
     * @return Loaded data as a 32 bit unsigned integer.
     */
    uint32_t load(uint32_t addr, uint32_t size);

    /**
     * @brief Stores data of specified size at a given memory address.
     *
     * Supports 8, 16, and 32 bit store sizes.
     *
     * @param addr Memory address to write to.
     * @param size Number of bits to store (8, 16, 32).
     * @param value Data to store (8 bit value).
     */
    void store(uint32_t addr, uint32_t size,uint32_t value);

    uint32_t getMemorySize(); 

private:
    
    std::vector<uint8_t> mem;

    /// memory in bytes (1 MiB = 2^20 bytes)
    static const uint32_t MEM_SIZE = 1 << 20;

    /* --- Private helper functions --- */

    /**
     * @brief Loads a single byte (8 bits) from memory.
     * @param addr Address to read from.
     * @return 8 bit value read from memory.
     */
    uint8_t loadByte(uint32_t addr);

    /**
     * @brief Stores a single byte (8 bits) into memory.
     * @param addr Address to write to.
     * @param value 8 bit value to store.
     */
    void storeByte(uint32_t addr, uint8_t value);

    /**
     * @brief Loads a half-word (16 bits) from memory.
     * @param addr Address to read from.
     * @return 16 bit value read from memory.
     */
    uint16_t loadHalf(uint32_t addr);

    /**
     * @brief Stores a half-word (16 bits) into memory.
     * @param addr Address to write to.
     * @param value 16 bit value to store.
     */
    void storeHalf(uint32_t addr, uint16_t value);

    /**
     * @brief Loads a word (32 bits) from memory.
     * @param addr Address to read from.
     * @return 32 bit value read from memory.
     */
    uint32_t loadWord(uint32_t addr);

    /**
     * @brief Stores a word (32 bits) into memory.
     * @param addr Address to write to.
     * @param value 32 bit value to store.
     */
    void storeWord(uint32_t addr, uint32_t value);
};

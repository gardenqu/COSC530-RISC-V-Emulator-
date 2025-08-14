/**
 * @class Register
 * @brief Represents the register file of the RISC-V CPU.
 *
 * This class manages 32 general-purpose 32-bit registers,
 * including special handling for the stack pointer (SP).
 * It provides read and write access to registers with
 * safeguards.
 */

#pragma once
#include <cstdint>
#include <array>


class Register {
public:
    /// Number of general purpose registers in RISC-V
    static const int NUM_REGS = 32;

    /**
     * @brief Constructs a Register file and initializes all registers to zero.
     */
    Register();

    /**
     * @brief Reads the value stored in the register at the given index.
     * @param index Index of the register to read (0-31).
     * @return The 32 bit value stored in the register.
     */
    uint32_t readFromRegister(uint32_t index);

    /**
     * @brief Writes a 32 bit value into the register at the given index.
     * @param index Index of the register to write (0-31).
     * @param value The 32 bit value to write into the register.
     */
    void writeToRegister(uint32_t index, uint32_t value);

    /**
     * @brief Sets the stack pointer register to the given value.
     * The SP register is register x2.
     * @param value The new value for the stack pointer.
     */
    void setSP(uint32_t value);

    /**
     * @brief Retrieves the current value of the stack pointer.
     * @return The 32 bit value of the stack pointer.
     */
    uint32_t getSP();

private:
    /// Array of 32 registers, each 32 bits wide
    // Initialized to zero by constructor
    std::array<uint32_t, NUM_REGS> R;  
};

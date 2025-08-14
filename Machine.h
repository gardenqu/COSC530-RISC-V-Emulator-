/**
 * @class Machine
 * @brief Represents the core RISC-V CPU components and controls execution.
 *
 * The Machine class manages the Program Counter (PC), the CPU registers,
 * memory bus interface, and provides stack operations.
 * It serves as the central hub for instruction execution.
 */


#pragma once
#include "Register.h"
#include <cstdint>
#include "Bus.h"
#include <string>
#include "ELFLoader.h"
#include "Decoder.h"
#include "ALU.h"


class Machine {
public:
    /**
     * @brief Constructs the Machine with a reference to DRAM and sets the entry point.
     *
     * @param memRef Reference to the DRAM memory to be accessed via the Bus.
     */
    Machine(DRAM& memRef);

    /**
     * @brief Performs sign extension on a given value.
     *
     * Extends the sign bit at the specified bit width to the full 32 bit integer.
     *
     * @param value The original value to sign-extend.
     * @param bitWidth The position of the sign bit.
     * @return The sign extended 32 bit value.
     */
   

    /**
     * @brief Pops a value from the stack (adjusts stack pointer and reads value).
     *
     * @return The 32 bit value popped from the stack.
     */
    uint32_t stackPop();

    /**
     * @brief Pushes a 32 bit value onto the stack.
     *
     * @param value The 32 bit value to push onto the stack.
     */
    void stackPush(uint32_t value);

    /**
     * @brief Gets the current value of the program counter.
     *
     * @return The current PC value.
     */
    uint32_t getPC() const;

    /**
     * @brief Sets the program counter to a new value.
     *
     * @param value The new PC value.
     */
    void setPC(uint32_t value);

    /**
    * Loads an ELF program from the specified file into memory via the bus.
    * Sets the program counter (PC) to the ELF entry point after loading.
    *
    * @param filename The path to the ELF file to load.
    * @throws std::runtime_error if the ELF file cannot be opened or is invalid.
    */

    void loadProgram(const std::string& filename); 

      /**
     * Dumps the entire contents of memory accessed through the bus
     * into the provided output stream as a flat binary.
     * This can be used for testing or saving the current memory state.
     *
     * @param out Output stream to write the memory dump to (e.g., std::ofstream).
     */ 
    void dumpMemory(std::ostream& out);

    /**
  * @brief Fetches the next instruction to be executed from memory.
  *
  * This function reads the instruction located at the current program counter (PC) address
  * in memory and then updates the PC to point to the following instruction.
  */
    void fetch();

    /**
     * @brief Decodes the previously fetched instruction.
     *
     * This function interprets the binary instruction fetched from memory, extracting fields
     * such as opcode, registers, immediate values, and instruction type.
     */
    void decode();


    /**
 * @brief Executes the currently decoded instruction.
 *
 * This function reads the decoded instruction fields and performs
 * the corresponding operation on the CPU registers and memory.
 * It handles all RISC-V instruction types including R,I,S, B, U,J,
 * and special instructions like JAL and JALR.
 *
 * The program counter (PC) and registers are updated as needed based
 * on the instruction.
 */

    void execute();

    

    struct Instruction {
        uint32_t instr=0;      // The fetched instruction (4 bytes)
        uint32_t left = 0;
        uint32_t right = 0;
        uint32_t result = 0;
        uint32_t disp=0;
        uint32_t strval=0;
        uint8_t rd = 0;
        uint8_t memop = 0;
        uint8_t aluop = 0;
    };

    


private:
    ELFLoader elf;
    uint32_t PC;         //Program Counter, points to the next instruction.
    Register R;          //Register file containing 32 general-purpose registers.
    Bus bus;             // Memory bus interface for accessing DRAM.
    Instruction instr;   // The current instruction 
    Decoder decoder;
    Decoder::DecodedInstr decodedInstr; // Decoder class for decoding the instructions 
    ALU alu;              // Arithmetic Logic Unit

    Decoder::InstrType getInstrTypeEnum(uint8_t opcode);

};

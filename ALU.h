/**
 * @class ALU
 * @brief Arithmetic Logic Unit responsible (ALU) for interpreting decoded instructions
 * and performing the corresponding arithmetic or logical operations.
 *
 * This class determines the ALU operation based on the decoded instruction fields
 * and implements the logic to execute these operations.
 */

#pragma once
#include <cstdint>
#include "Decoder.h"


class ALU {
public:

   

    /**
     * @enum AluOp
     * @brief Enumeration of all supported ALU operations.
     *
     * These represent the low level operations the ALU can perform,
     * such as arithmetic, bitwise logic, shifts, and comparisons.
     */
    enum AluOp {
        Nop,         // No operation (do nothing)
        Add,         // Signed addition
        Sub,         // Signed subtraction
        Mul,         // Signed multiplication
        Div,         // Signed division
        DivU,        // Unsigned division
        Rem,         // Signed remainder (modulo)
        RemU,        // Unsigned remainder (modulo)
        LeftShift,   // Logical left shift 
        RightShiftA, // Arithmetic right shift 
        RightShiftL, // Logical right shift 
        Or,          // Bitwise inclusive OR (|)
        Xor,         // Bitwise exclusive OR (^)
        And,         // Bitwise AND 
        Slt,         // Set on less than (signed)
        SltU,        // Set on less than unsigned
        Cmp,         // Compare operation producing bitfield result (used for branches)
    };

    /**
     * @brief Determines the ALU operation for a fully decoded instruction.
     *
     * Uses the instruction's opcode, funct3, funct7, and other fields
     * to map it to a corresponding ALU operation from the AluOp enum.
     *
     * @param instr The decoded instruction to analyze.
     * @return The matching ALU operation.
     */
    AluOp getAluOp(const Decoder::DecodedInstr& instr);

    /**
 * @brief Executes the specified ALU operation on two source operands.
 *
 * This function performs the arithmetic or logical operation defined by
 * the given AluOp enumeration value, using the provided source operands.
 * The result is written to the output parameter.
 *
 * @param aluop  The ALU operation to perform (add, sub, mul, ect).
 * @param src1   The first source operand.
 * @param src2   The second source operand.
 * @param result Reference to the variable where the operation result will be stored.
 */
    void execute(AluOp aluop, uint32_t src1, uint32_t src2, uint32_t& result);

private:

    

    /**
     * @brief Decodes R type instruction fields to an ALU operation.
     *
     * Uses funct3 and funct7 to identify the exact R type ALU operation.
     *
     * @param funct3 The funct3 field of the instruction.
     * @param funct7 The funct7 field of the instruction.
     * @return Corresponding AluOp enum value.
     */
    AluOp getRtypeAluOp(uint8_t funct3, uint8_t funct7);

    /**
     * @brief Decodes I type instruction fields to an ALU operation.
     *
     * Uses opcode, funct3, and immediate value where needed.
     *
     * @param opcode The opcode field of the instruction.
     * @param funct3 The funct3 field of the instruction.
     * @param imm The immediate value associated with the instruction.
     * @return Corresponding AluOp enum value.
     */
    AluOp getITypeAluOp(uint8_t opcode, uint8_t funct3, uint32_t imm);

    /**
     * @brief Decodes U type instructions to an ALU operation.
     *
     * Handles instructions like LUI and AUIPC, which involve immediate and PC operations.
     *
     * @param opcode The opcode field of the instruction.
     * @return Corresponding AluOp enum value.
     */
    AluOp getUTypeAluOp(uint8_t opcode);

    /**
     * @brief Decodes S type instructions to an ALU operation.
     *
     * Typically used for store instructions that calculate memory addresses.
     *
     * @param funct3 size of the data being stored
     * @return Corresponding AluOp enum value.
     */
    AluOp getSTypeAluOp(uint8_t funct3);

    /**
     * @brief Decodes B type instructions to an ALU operation.
     *
     * Used for branch instructions to compare registers.
     *
     * @param funct3 The funct3 field defining branch condition.
     * @return Corresponding AluOp enum value.
     */
    AluOp getBTypeAluOp(uint8_t funct3);

    /**
     * @brief Decodes J type instructions to an ALU operation.
     *
     * Handles jump instructions which typically add immediate to PC.
     *
     * @param opcode The opcode field of the instruction.
     * @return Corresponding AluOp enum value.
     */
    AluOp getJTypeAluOp(uint8_t opcode);



    /**
    * @brief Determines the ALU operation for J type instructions (e.g., JAL).
    *
    * @param opcode The opcode field of the instruction.
    * @param funct3 The funct3 field of the instruction
    * @return Corresponding ALU operation enum value.
    * 
    */

    ALU::AluOp getJalTypeAluOp(uint32_t opcode, uint8_t funct3);

    /**
    * @brief Determines the ALU operation for SYSTEM instructions (opcode 0x73).
    *
    * @param opcode The opcode field of the instruction.
    * @param instr The full 32 bit instruction word.
    * @return Corresponding ALU operation enum value.
    *
    */

    ALU::AluOp getSystemAluOp(uint8_t opcode, uint32_t instr);


};

#include "Decoder.h"
#include "Constants.h"

Decoder::Decoder() {
    initDecodeTable();
}

int32_t Decoder::signExtend(uint32_t value, int bitWidth) {
    int32_t signedValue = (int32_t)(value << (32 - bitWidth));
    return signedValue >> (32 - bitWidth);
}

Decoder::DecodedInstr Decoder::decode(uint32_t instr) {
    uint8_t opcode = instr & 0x7F;

    if (decodeTable[opcode]) {
        return decodeTable[opcode](instr);
    }
    else {
        std::cout << "Unknown Opcode " << std::to_string(opcode) << std::endl;
        return DecodedInstr{};
    }
}

void Decoder::initDecodeTable() {
    decodeTable[0b0110011] = decodeR; // OP

    decodeTable[0b0010011] = decodeI; // OP-IMM
    decodeTable[0b0000011] = decodeI; // LOAD
    decodeTable[0b1100111] = decodeI; // JALR
    decodeTable[0b1110011] = decodeI; // SYSTEM

    decodeTable[0b0100011] = decodeS; // STORE
    decodeTable[0b1100011] = decodeB; // BRANCH

    decodeTable[0b0110111] = decodeU; // LUI
    decodeTable[0b0010111] = decodeU; // AUIPC

    decodeTable[0b1101111] = decodeJ; // JAL
}

Decoder::DecodedInstr Decoder::decodeR(uint32_t instr) {
    return DecodedInstr(
        uint8_t(instr & 0x7F),              // opcode
        uint8_t((instr >> 12) & 0x07),      // funct3
        uint8_t((instr >> 25) & 0x7F),      // funct7
        uint8_t((instr >> 7) & 0x1F),       // rd
        uint8_t((instr >> 15) & 0x1F),      // rs1
        uint8_t((instr >> 20) & 0x1F),      // rs2
        0,                                  // imm
        "R"                                 // type
    );
}

Decoder::DecodedInstr Decoder::decodeI(uint32_t instr) {
    uint32_t opcode = uint8_t(instr & 0x7F);
    uint32_t funct3 = uint8_t((instr >> 12) & 0x07);
    uint32_t rd = uint8_t((instr >> 7) & 0x1F);
    uint32_t rs1 = uint8_t((instr >> 15) & 0x1F);
    uint32_t imm12 = (instr >> 20) & 0xFFF;
    int32_t imm = signExtend(imm12, 12);

    // Detect ECALL instruction: opcode=0x73, funct3=0, rd=0, rs1=0, imm12=0
    if (opcode == 0x73 && funct3 == 0 && rd == 0 && rs1 == 0 && imm12 == 0) {
        return DecodedInstr(
            opcode,     // opcode
            funct3,     // funct3
            0,          // funct7 unused
            rd,         // rd
            rs1,        // rs1
            0,          // rs2 unused
            0,          // imm unused for ECALL
            "ECALL"     // type
        );
    }


    // Detect JALR: opcode=0x67 (0b1100111), funct3=0
    if (opcode == 0x67 && funct3 == 0) {
        // JALR is I-type with rs1 and imm
        return DecodedInstr(
            opcode,
            funct3,
            0,          // funct7 unused
            rd,
            rs1,
            0,
            imm,
            "JALR"
        );
    }

    // normal I-type
    return DecodedInstr(
        opcode,     // opcode
        funct3,     // funct3
        0,          // funct7 unused
        rd,         // rd
        rs1,        // rs1
        0,          // rs2 unused
        imm,        // signed immediate
        "I"         // type
    );
}


Decoder::DecodedInstr Decoder::decodeS(uint32_t instr) {
    uint8_t imm4_0 = (instr >> 7) & 0x1F;   // bits 11:7
    uint8_t imm11_5 = (instr >> 25) & 0x7F;  // bits 31:25

    int32_t imm = signExtend((imm11_5 << 5) | imm4_0, BITWIDTH_12);

    return DecodedInstr(
        uint8_t(instr & 0x7F),              // opcode
        uint8_t((instr >> 12) & 0x07),      // funct3
        0,                                  // funct7 unused
        0,                                  // rd unused
        uint8_t((instr >> 15) & 0x1F),      // rs1
        uint8_t((instr >> 20) & 0x1F),      // rs2
        imm,                                // signed immediate
        "S"                                 // type
    );
}

Decoder::DecodedInstr Decoder::decodeB(uint32_t instr) {
    uint32_t imm12 = (instr >> 31) & 0x1;    // bit 31
    uint32_t imm10_5 = (instr >> 25) & 0x3F; // bits 30:25
    uint32_t imm4_1 = (instr >> 8) & 0xF;    // bits 11:8
    uint32_t imm11 = (instr >> 7) & 0x1;     // bit 7

    uint32_t immCombined =
        (imm12 << 12) |
        (imm11 << 11) |
        (imm10_5 << 5) |
        (imm4_1 << 1);

    int32_t imm = signExtend(immCombined, 13);

    return DecodedInstr(
        uint8_t(instr & 0x7F),              // opcode
        uint8_t((instr >> 12) & 0x07),      // funct3
        0,                                  // funct7 unused
        0,                                  // rd unused
        uint8_t((instr >> 15) & 0x1F),      // rs1
        uint8_t((instr >> 20) & 0x1F),      // rs2
        imm,                                // signed immediate
        "B"                                 // type
    );
}

Decoder::DecodedInstr Decoder::decodeU(uint32_t instr) {
    return DecodedInstr(
        uint8_t(instr & 0x7F),              // opcode
        0,                                  // funct3
        0,                                  // funct7 unused
        uint8_t((instr >> 7) & 0x1F),       // rd
        0,                                  // rs1
        0,                                  // rs2
        uint32_t(instr & 0xFFFFF000),       // immediate
        "U"                                 // type
    );
}

Decoder::DecodedInstr Decoder::decodeJ(uint32_t instr) {
    
    uint32_t imm20 = (instr >> 31) & 0x1;     // bit 31
    uint32_t imm10_1 = (instr >> 21) & 0x3FF; // bits [30:21]
    uint32_t imm11 = (instr >> 20) & 0x1;     // bit 20
    uint32_t imm19_12 = (instr >> 12) & 0xFF; // bits [19:12]

    uint32_t immCombined =
        (imm20 << 20) |
        (imm19_12 << 12) |
        (imm11 << 11) |
        (imm10_1 << 1);

    int32_t imm = signExtend(immCombined, 21);

    return DecodedInstr(
        uint8_t(instr & 0x7F),              // opcode
        0,                                  // funct3 unused
        0,                                  // funct7 unused
        uint8_t((instr >> 7) & 0x1F),       // rd
        0,                                  // rs1 unused
        0,                                  // rs2 unused
        imm,                                // signed immediate
        "J"                                 // type
    );
}

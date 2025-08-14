#include "ALU.h"
#include <map>

static const std::map<std::pair<uint8_t, uint8_t>, ALU::AluOp> rtypeAluMap = {
    {{0x0, 0x00}, ALU::AluOp::Add},
    {{0x0, 0x20}, ALU::AluOp::Sub},
    {{0x0, 0x01}, ALU::AluOp::Mul},
    {{0x7, 0x00}, ALU::AluOp::And},
    {{0x6, 0x00}, ALU::AluOp::Or},
    {{0x4, 0x00}, ALU::AluOp::Xor},
    {{0x1, 0x00}, ALU::AluOp::LeftShift},
    {{0x5, 0x00}, ALU::AluOp::RightShiftL},
    {{0x5, 0x20}, ALU::AluOp::RightShiftA}
};

static const std::map<uint8_t, ALU::AluOp> itypeAluMap = {
    {0x0,  ALU::AluOp::Add},          
    {0x2,  ALU::AluOp::Slt},          
    {0x3,  ALU::AluOp::SltU},         
    {0x4,  ALU::AluOp::Xor},          
    {0x6,  ALU::AluOp::Or},           
    {0x7,  ALU::AluOp::And},          
    {0x1,  ALU::AluOp::LeftShift}     
};
static const std::map<uint8_t, ALU::AluOp> utypeAluMap = {
    {0x37,ALU::AluOp::Add},  
    {0x17, ALU::AluOp::Add}   
};

static const std::map<uint8_t, ALU::AluOp> stypeAluMap = {
    {0x23, ALU::AluOp::Add}   
};

static const std::map<uint8_t, ALU::AluOp> btypeAluMap = {
    {0x0, ALU::AluOp::Cmp},  
    {0x1, ALU::AluOp::Cmp},  
    {0x4, ALU::AluOp::Cmp},  
    {0x5, ALU::AluOp::Cmp},  
    {0x6, ALU::AluOp::Cmp},  
    {0x7, ALU::AluOp::Cmp}   
};

static const std::map<uint8_t, ALU::AluOp> jtypeAluMap = {
    {0x6F, ALU::AluOp::Nop}   
};




void ALU::execute(AluOp aluop, uint32_t src1, uint32_t src2, uint32_t& result)
{
    switch (aluop) {
    case AluOp::Add:
        result = src1 + src2;
        break;

    case AluOp::Sub:
        result = src1 - src2;
        break;

    case AluOp::Mul:
        result = src1 * src2;
        break;

    case AluOp::And:
        result = src1 & src2;
        break;

    case AluOp::Or:
        result = src1 | src2;
        break;

    case AluOp::Xor:
        result = src1 ^ src2;
        break;

    case AluOp::LeftShift:
        result = src1 << (src2 & 0x1F);  // 5 bits for shift
        break;

    case AluOp::RightShiftL:
        result = src1 >> src2;
        break;

    case AluOp::RightShiftA:
        result = static_cast<int32_t>(src1) >> src2;
        break;

    case AluOp::Slt:
        if (static_cast<int32_t>(src1) < static_cast<int32_t>(src2))
        {
            result = 1;
        }
        else 
        { result = 0; 
        }

        break;

    case AluOp::SltU:
        if (src1 < src2) 
        { 
            result = 1; 
        }
        else 
        { 
            result = 0; 
        }
        break;

    case AluOp::Cmp:
        if (src1 == src2) 
        {
            result = 1;
        }
        else { 
            result = 0; 
        }
        break;

    case AluOp::Nop:
    default:
        result = 0;
        break;
    }
}


ALU::AluOp ALU::getAluOp(const Decoder::DecodedInstr& instr)
{
    if (instr.type == "R") {
        return getRtypeAluOp(instr.funct3, instr.funct7);
    }
    else if (instr.type == "I") 
    {
        return getITypeAluOp(instr.opcode, instr.funct3, static_cast<uint32_t>(instr.imm));
    }
    else if (instr.type == "U") 
    {
        return getUTypeAluOp(instr.opcode);
    }
    else if (instr.type == "S") 
    {
        return getSTypeAluOp(instr.opcode);
    }
    else if (instr.type == "B") 
    {
        return getBTypeAluOp(instr.funct3);
    }
    else if (instr.type == "J") 
    {
        return getJTypeAluOp(instr.opcode);
    }
    else if (instr.type == "JAL") 
    {
        return getJalTypeAluOp(instr.opcode, instr.funct3);
    }
    else if (instr.type == "ECALL") {
        return getSystemAluOp(instr.opcode, instr.funct3); 
    }

    // unsupported instruction type
    return AluOp::Nop;
}


ALU::AluOp ALU::getRtypeAluOp(uint8_t funct3, uint8_t funct7)
{
    auto it = rtypeAluMap.find({ funct3, funct7 });
    if (it != rtypeAluMap.end()) {
        return it->second;
    }
    return AluOp::Nop;

}

ALU::AluOp ALU::getITypeAluOp(uint8_t opcode, uint8_t funct3, uint32_t imm) {


    uint8_t funct7 = ((imm & 0xFFF) >> 5) & 0x7F; //extract bits [11:5]

    if (funct3 == 0x5) { // shift right instructions
        if (funct7 == 0x00) return AluOp::RightShiftL;
        else if (funct7 == 0x20) return AluOp::RightShiftA;
        else return AluOp::Nop;
    }

    auto it = itypeAluMap.find(funct3);
    if (it != itypeAluMap.end()) {
        return it->second;
    }
    return AluOp::Nop;
}


ALU::AluOp ALU::getUTypeAluOp(uint8_t opcode) {
    auto it = utypeAluMap.find(opcode);
    if (it != utypeAluMap.end()) {
        return it->second;
    }
    return AluOp::Nop;
}

ALU::AluOp ALU::getSTypeAluOp(uint8_t funct3) {
    auto it = stypeAluMap.find(funct3);
    if (it != stypeAluMap.end()) {
        return it->second;
    }
    return AluOp::Nop;
}


ALU::AluOp ALU::getBTypeAluOp(uint8_t funct3) {
    auto it = btypeAluMap.find(funct3);
    if (it != btypeAluMap.end()) {
        return it->second;
    }
    return AluOp::Nop;
}

ALU::AluOp ALU::getJTypeAluOp(uint8_t opcode) {
    auto it = jtypeAluMap.find(opcode);
    if (it != jtypeAluMap.end()) {
        return it->second;
    }
    return AluOp::Nop;
}


ALU::AluOp ALU::getJalTypeAluOp(uint32_t opcode, uint8_t funct3)
{
    switch (opcode) {
    case 0x6F: // JAL
        return AluOp::Nop; // Control logic handles PC update and link

    case 0x67: // JALR
        if (funct3 == 0x0) return AluOp::Add; // rd = rs1 + imm
        else return AluOp::Nop;

    default:
        return AluOp::Nop;
    }
}

ALU::AluOp ALU::getSystemAluOp(uint8_t opcode, uint32_t instr) {
    if (opcode != 0x73) return AluOp::Nop;

    return AluOp::Nop;


}






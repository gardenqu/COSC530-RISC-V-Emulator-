#pragma once
#include <cstdint>

constexpr uint8_t SP_REG = 2;               // Register index for stack pointer (x2)
constexpr uint8_t WORD_SIZE_BITS = 32;      // 32 bits in a full word
constexpr uint8_t HALF_WORD_SIZE_BITS = 16; // 16 bits (half word) 
constexpr uint8_t BYTE_SIZE = 8;             // 8 bits per byte
constexpr uint8_t THREE_BYTE_SIZE = 24;      // 24 bits (3 bytes)
constexpr uint8_t BITWIDTH_12 = 12; // 12 bit width


constexpr uint8_t WORD_SIZE_BYTES = WORD_SIZE_BITS / 8; // 4 bytes per 32-bit word

static const int NUM_REGS = 32;


constexpr uint32_t MEMORY_START = 0x00000000;
constexpr uint32_t MEMORY_SIZE = 0x00100000; // 1 MiB

constexpr uint32_t STACK_BOTTOM = 0x000e0000; // Lowest stack address
constexpr uint32_t STACK_TOP = MEMORY_SIZE; // Highest stack address 

static constexpr int EI_NIDENT = 16;



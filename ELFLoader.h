
/*
* @class ELFLoader
* @brief Loads ELF(Executable and Linkable Format) files into memory via a Bus interface.
*
* This class reads and parses 32 - bit ELF executable files specifically for RISC - V architecture.
* It validates the ELF header, processes program headers, and loads executable segments into memory.
*/

#pragma once
#include <cstdint>
#include "Bus.h"
#include "Constants.h"
#include <string>


class ELFLoader {

private:


    /**
     * @struct Ehdr
     * @brief Represents the ELF file header for 32-bit ELF files.
     *
     * Contains data about the ELF file such as entry point, offsets to program and section headers,
     * file type, machine architecture, and version.
     */
    struct Ehdr {
        unsigned char e_ident[EI_NIDENT];
        uint16_t e_type;
        uint16_t e_machine;
        uint32_t e_version;
        uint32_t e_entry;
        uint32_t e_phoff;
        uint32_t e_shoff;
        uint32_t e_flags;
        uint16_t e_ehsize;
        uint16_t e_phentsize;
        uint16_t e_phnum;
        uint16_t e_shentsize;
        uint16_t e_shnum;
        uint16_t e_shstrndx;
    };


    /**
     * @enum CHECKS
     * @brief Constants used for validating ELF files and parsing headers.
     */
    enum CHECKS{
        num = 0x7F,
        E = 'E',
        L = 'L',
        F = 'F',

        EXEC=2,
        RISCV= 0xF3,
        TYPE=1,
        LOAD=1
    
    };

    /**
    * @struct Phdr
    * @brief Represents a program header entry for 32-bit ELF files.
    *
    * Contains information about a segment to be loaded into memory,
    * including file offsets, virtual addresses, sizes, and flags.
    */
    struct Phdr {
        uint32_t p_type;
        uint32_t p_offset;
        uint32_t p_vaddr;
        uint32_t p_paddr;
        uint32_t p_filesz;
        uint32_t p_memsz;
        uint32_t p_flags;
        uint32_t p_align;
    };

public:
    
    ELFLoader() = default;



    /**
     * @brief Loads an ELF executable file into memory using the provided Bus.
     *
     * Reads the ELF header and program headers, validates the file,
     * and writes all LOAD segments into memory via the bus interface.
     *
     * @param filename Path to the ELF file to load
     * @param bus Reference to the Bus object for memory access
     * @return The entry point address from the ELF header 
     * 
     * @throws std::runtime_error if the ELF file is invalid or cannot be loaded
     */
    
    uint32_t loadELF(const std::string& filename, Bus& bus);

};

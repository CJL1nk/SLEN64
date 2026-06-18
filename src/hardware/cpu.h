//
// Created by CJ on 6/17/26.
//
// Emulator of a VR4300 CPU, a MIPS III ISA CPU

#ifndef SLEN64_CPU_H
#define SLEN64_CPU_H

#include <stdint.h>

#define CPU_FREQUENCY 93750000 // 93.75 MHz
#define INSTRUCTION_CACHE_SIZE 16384
#define DATA_CACHE_SIZE 8192

#define NUM_REGISTERS 32

typedef uint32_t m_instruction_t; // 32-bit wide instructions
typedef uint64_t m_register_t;    // 64-bit wide registers
typedef double m_fp_register_t;   // Whatever the fuck

typedef struct {
    uint64_t registers[32];
} cop0;

typedef struct {
    uint64_t registers[16];
} cop1;

typedef struct {
    m_register_t pc;
    m_register_t sp;
    m_register_t hi;
    m_register_t lo;

    m_register_t registers[NUM_REGISTERS];

    // TODO: Implement these coprocessors
    cop0 cop0;
    cop1 cop1;

    uint8_t* instruction_cache;
    uint8_t* data_cache;
} cpu_t;

/**
 * Initializes and clears CPU data
 * @return Pointer to CPU object
 */
cpu_t* cpu_init();

/**
 * Executes an instruction and updates registers accordingly
 * @param cpu CPU to update and execute on
 * @param instruction 32-bit instruction word
 */
inline void execute(cpu_t* cpu, const m_instruction_t* instruction);

inline uint8_t opcode(const m_instruction_t* instruction);
inline uint8_t rs(const m_instruction_t* instruction);
inline uint8_t rt(const m_instruction_t* instruction);
inline uint8_t rd(const m_instruction_t* instruction);
inline uint8_t shamt(const m_instruction_t* instruction);
inline uint8_t funct(const m_instruction_t* instruction);
inline uint16_t imm(const m_instruction_t* instruction);

inline m_register_t* reg_from(cpu_t* cpu, uint8_t reg_idx);

/*
 * CPU operations
 * TODO: Fix BEQ and other instructions that need it
 */

inline void add(cpu_t* cpu, const m_instruction_t* instruction);
inline void addi(cpu_t* cpu, const m_instruction_t* instruction);
inline void addiu(cpu_t* cpu, const m_instruction_t* instruction);
inline void addu(cpu_t* cpu, const m_instruction_t* instruction);

inline void and(cpu_t* cpu, const m_instruction_t* instruction);
inline void andi(cpu_t* cpu, const m_instruction_t* instruction);

// TODO: BCzF
// TODO: BCzFL
// TODO: BCzT
// TODO: BCzTL

inline void beq(cpu_t* cpu, const m_instruction_t* instruction);
inline void beql(cpu_t* cpu, const m_instruction_t* instruction);

inline void sub(cpu_t* cpu, const m_instruction_t* instruction);
inline void subu(cpu_t* cpu, const m_instruction_t* instruction);

inline void xor(cpu_t* cpu, const m_instruction_t* instruction);
inline void xori(cpu_t* cpu, const m_instruction_t* instruction);

#endif //SLEN64_CPU_H
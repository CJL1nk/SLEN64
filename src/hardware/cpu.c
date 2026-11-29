//
// Created by CJ on 6/17/26.
//

#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>

cpu_t* cpu_init() {

    cpu_t* cpu = (cpu_t*) malloc(sizeof(cpu_t));

    cpu->pc = 0;
    cpu->next = 0;
    //cpu->rom = loadROM();

    cpu->instruction_cache = (uint8_t*) malloc(INSTRUCTION_CACHE_SIZE);
    cpu->data_cache = (uint8_t*) malloc(DATA_CACHE_SIZE);

    return cpu;
}

void execute(cpu_t* cpu, const m_instruction_t* instruction) {

    int branch = 0;

    switch (opcode(instruction)) {
        case 0b000000: { // non-immediate basic arithmetic/logical
            switch (funct(instruction)) {
                case 0b100000: add(cpu, instruction);    break;
                case 0b100001: addu(cpu, instruction);   break;
                case 0b100010: sub(cpu, instruction);    break;
                case 0b100011: subu(cpu, instruction);   break;
                case 0b101010: slt(cpu, instruction);    break;
                case 0b101011: sltu(cpu, instruction);   break;
                case 0b100100: and(cpu, instruction);    break;
                case 0b100101: or(cpu, instruction);     break;
                case 0b100110: xor(cpu, instruction);    break;
                case 0b100111: nor(cpu, instruction);    break;
                case 0b101100: dadd(cpu, instruction);   break;
                case 0b101101: daddu(cpu, instruction);  break;
                case 0b101110: dsub(cpu, instruction);   break;
                case 0b101111: dsubu(cpu, instruction);  break;

                case 0b000000: sll(cpu, instruction);    break;
                case 0b000010: srl(cpu, instruction);    break;
                case 0b000011: sra(cpu, instruction);    break;
                case 0b000100: sllv(cpu, instruction);   break;
                case 0b000110: srlv(cpu, instruction);   break;
                case 0b000111: srav(cpu, instruction);   break;
                case 0b111000: dsll(cpu, instruction);   break;
                case 0b111010: dsrl(cpu, instruction);   break;
                case 0b111011: dsra(cpu, instruction);   break;
                case 0b010100: dsllv(cpu, instruction);  break;
                case 0b010110: dsrlv(cpu, instruction);  break;
                case 0b010111: dsrav(cpu, instruction);  break;
                case 0b111100: dsll32(cpu, instruction); break;
                case 0b111110: dsrl32(cpu, instruction); break;
                case 0b111111: dsra32(cpu, instruction); break;

                case 0b011000: mult(cpu, instruction);   break;
                case 0b011001: multu(cpu, instruction);  break;
                case 0b011010: div_s(cpu, instruction);  break;
                case 0b011011: divu(cpu, instruction);   break;
                case 0b010000: mfhi(cpu, instruction);   break;
                case 0b010010: mflo(cpu, instruction);   break;
                case 0b010001: mthi(cpu, instruction);   break;
                case 0b010011: mtlo(cpu, instruction);   break;
                case 0b011100: dmult(cpu, instruction);  break;
                case 0b011101: dmultu(cpu, instruction); break;
                case 0b011110: ddiv(cpu, instruction);   break;
                case 0b011111: ddivu(cpu, instruction);  break;

                default: printf("Unimplemented funct: %d for opcode %d\n", funct(instruction), opcode(instruction));
            }
            break;
        }
        case 0b001000: addi(cpu, instruction);   break;
        case 0b001001: addiu(cpu, instruction);  break;
        case 0b001010: slti(cpu, instruction);   break;
        case 0b001011: sltiu(cpu, instruction);  break;
        case 0b001100: andi(cpu, instruction);   break;
        case 0b001101: ori(cpu, instruction);    break;
        case 0b001110: xori(cpu, instruction);   break;
        case 0b011000: daddi(cpu, instruction);  break;
        case 0b011001: daddiu(cpu, instruction); break;
        case 0b000100: branch = beq(cpu, instruction);  break;
        case 0b010100: branch = beql(cpu, instruction); break;

        default: printf("Unimplemented opcode: %d\n", opcode(instruction));
    }

    if (branch) { // If branched, skip to next instruction in line, next fetch will make this update to the branched spot (expected with MIPS III)
        cpu->next += 4;
        return;
    }
    cpu->next = cpu->pc += 4;
    cpu->pc = cpu->next;

    cpu->registers[0] = 0; // Lock 0 register to 0
}

uint8_t* loadROM() {
    const int BUFFER_SIZE = 33554432;
    uint8_t* bytes = (uint8_t*)malloc(BUFFER_SIZE);

    FILE* file = fopen("../rom/zeldamajora.z64", "rb");

    size_t bytesRead = fread(bytes, 1, BUFFER_SIZE, file);

    fclose(file);

    return bytes;
}

// REGISTER OPERATIONS =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

m_instruction_t fetch(const cpu_t* cpu) {
    return cpu->rom[cpu->next/4];
}

uint8_t opcode(const m_instruction_t* instruction) {
    return (*instruction >> 26) & 0x3F;
}

uint8_t rs(const m_instruction_t* instruction) {
    return (*instruction >> 21) & 0x1F;
}

uint8_t rt(const m_instruction_t* instruction) {
    return (*instruction >> 16) & 0x1F;
}

uint8_t rd(const m_instruction_t* instruction) {
    return (*instruction >> 11) & 0x1F;
}

uint8_t shamt(const m_instruction_t* instruction) {
    return (*instruction >> 6) & 0x1F;
}

uint8_t funct(const m_instruction_t* instruction) {
    return (*instruction) & 0x3F;
}

uint16_t imm(const m_instruction_t* instruction) {
    return (*instruction) & 0xFFFF;
}

uint16_t off(const m_instruction_t* instruction) { // Same thing as imm, just renamed for code clarity
    return (*instruction) & 0xFFFF;
}

m_register_t* reg(cpu_t* cpu, const uint8_t reg_idx) {
    //printf("Retrieved value %ld from register %d\n", cpu->registers[reg_idx], reg_idx);
    return &cpu->registers[reg_idx];
}

m_register_t* cop0_reg_from(cpu_t* cpu, const uint8_t reg_idx) {
    return &cpu->cop0.registers[reg_idx];
}

m_register_t* cop1_reg_from(cpu_t* cpu, const uint8_t reg_idx) {
    return &cpu->cop1.registers[reg_idx];
}

/*
 * CPU INSTRUCTIONS =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
 * TODO: Handle overflows
 * TODO: Verify correctness of delay slot logic (BEQ)
 * TODO: Fix SUB and such as (INT32_MIN - 1) is undefined behavior. Same with double-word operations
 */

// ALU Immediate Instructions =-=-=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-=-=-=-=-

void addi(cpu_t* cpu, const m_instruction_t* instruction) {
    const int32_t result = (int32_t)*reg(cpu, rs(instruction)) + (int32_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = signextend(result);
}

void addiu(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint32_t result = (uint32_t)*reg(cpu, rs(instruction)) + (int32_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = signextend(result);
}

void slti(cpu_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rs(instruction)) < (int32_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = result;
}

void sltiu(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rs(instruction)) < (uint64_t)(int64_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = result;
}

void andi(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rt(instruction)) = *reg(cpu, rs(instruction)) & (uint64_t)imm(instruction);
}

void ori(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rt(instruction)) = *reg(cpu, rs(instruction)) | (uint64_t)imm(instruction);
}

void xori(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rt(instruction)) = *reg(cpu, rs(instruction)) ^ (uint64_t)imm(instruction);
}

// TODO: LUI

void daddi(cpu_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rs(instruction)) + (int64_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = result;
}

void daddiu(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rs(instruction)) + (int64_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = result;
}

// ALU Three-operand Type Instructions =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-

void add(cpu_t* cpu, const m_instruction_t* instruction) {
    const int32_t result = (int32_t)*reg(cpu, rs(instruction)) + (int32_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = signextend(result);
}

void addu(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint32_t result = (uint32_t)*reg(cpu, rs(instruction)) + (uint32_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = signextend(result);
}

void sub(cpu_t* cpu, const m_instruction_t* instruction) {
    const int32_t result = (int32_t)*reg(cpu, rs(instruction)) - (int32_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = signextend(result);
}

void subu(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint32_t result = (uint32_t)*reg(cpu, rs(instruction)) - (uint32_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = signextend(result);
}

void slt(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = (int64_t)*reg(cpu, rs(instruction)) < (int64_t)*reg(cpu, rt(instruction));
}

void sltu(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = *reg(cpu, rs(instruction)) < *reg(cpu, rt(instruction));
}

void and(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = *reg(cpu, rs(instruction)) & *reg(cpu, rt(instruction));
}

void or(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = *reg(cpu, rs(instruction)) | *reg(cpu, rt(instruction));
}

void xor(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = *reg(cpu, rs(instruction)) ^ *reg(cpu, rt(instruction));
}

void nor(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = ~(*reg(cpu, rs(instruction)) | *reg(cpu, rt(instruction)));
}

void dadd(cpu_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rs(instruction)) + (int64_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = result;
}

void daddu(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rs(instruction)) + *reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = result;
}

void dsub(cpu_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rs(instruction)) - (int64_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = result;
}

void dsubu(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rs(instruction)) - *reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = result;
}

// Shift Instructions =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

// This stands for super lovely lady
// A reference to my girlfriend
void sll(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint32_t result = (uint32_t)*reg(cpu, rt(instruction)) << shamt(instruction);
    *reg(cpu, rd(instruction)) = signextend(result);
}

void srl(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint32_t result = (uint32_t)*reg(cpu, rt(instruction)) >> shamt(instruction);
    *reg(cpu, rd(instruction)) = signextend(result);
}

void sra(cpu_t* cpu, const m_instruction_t* instruction) {
    const int32_t result = (int32_t)*reg(cpu, rt(instruction)) >> shamt(instruction);
    *reg(cpu, rd(instruction)) = signextend(result);
}

void sllv(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x1F;
    const uint32_t result = (uint32_t)*reg(cpu, rt(instruction)) << shift;
    *reg(cpu, rd(instruction)) = signextend(result);
}

void srlv(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x1F;
    const uint32_t result = (uint32_t)*reg(cpu, rt(instruction)) >> shift;
    *reg(cpu, rd(instruction)) = signextend(result);
}

void srav(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x1F;
    const int32_t result = (int32_t)*reg(cpu, rt(instruction)) >> shift;
    *reg(cpu, rd(instruction)) = signextend(result);
}

void dsll(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rt(instruction)) << shamt(instruction);
    *reg(cpu, rd(instruction)) = result;
}

void dsrl(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rt(instruction)) >> shamt(instruction);
    *reg(cpu, rd(instruction)) = result;
}

void dsra(cpu_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rt(instruction)) >> shamt(instruction);
    *reg(cpu, rd(instruction)) = (uint64_t)result;
}

void dsllv(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x3F;
    const uint64_t result = *reg(cpu, rt(instruction)) << shift;
    *reg(cpu, rd(instruction)) = result;
}

void dsrlv(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x3F;
    const uint64_t result = *reg(cpu, rt(instruction)) >> shift;
    *reg(cpu, rd(instruction)) = result;
}

void dsrav(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x3F;
    const int64_t result = (int64_t)*reg(cpu, rt(instruction)) >> shift;
    *reg(cpu, rd(instruction)) = (uint64_t)result;
}

void dsll32(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rt(instruction)) << (shamt(instruction) + 32);
    *reg(cpu, rd(instruction)) = result;
}

void dsrl32(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rt(instruction)) >> (shamt(instruction) + 32);
    *reg(cpu, rd(instruction)) = result;
}

void dsra32(cpu_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rt(instruction)) >> (shamt(instruction) + 32);
    *reg(cpu, rd(instruction)) = (uint64_t)result;
}

// Multiply/Divide Instructions =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

void mult(cpu_t* cpu, const m_instruction_t* instruction) {
    const int64_t x = (int32_t)*reg(cpu, rs(instruction));
    const int64_t y = (int32_t)*reg(cpu, rt(instruction));
    const int64_t result = x * y;

    cpu->lo = signextend((uint32_t)result);
    cpu->hi = signextend((uint32_t)(result >> 32));
}

void multu(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint64_t x = (uint32_t)*reg(cpu, rs(instruction));
    const uint64_t y = (uint32_t)*reg(cpu, rt(instruction));
    const uint64_t result = x * y;

    cpu->lo = signextend((uint32_t)result);
    cpu->hi = signextend((uint32_t)(result >> 32));
}

void div_s(cpu_t* cpu, const m_instruction_t* instruction) {
    const int32_t x = (int32_t)*reg(cpu, rs(instruction));
    const int32_t y = (int32_t)*reg(cpu, rt(instruction));

    if (y == 0) { // Undefined behavior, do whatever
        cpu->lo = (x < 0) ? 1 : UINT64_MAX;
        cpu->hi = signextend((uint32_t)x);
    } else if (x == INT32_MIN && y == -1) { // Overflow case
        cpu->lo = 0xFFFFFFFF80000000;
        cpu->hi = 0;
    } else {
        cpu->lo = signextend((uint32_t)(x / y));
        cpu->hi = signextend((uint32_t)(x % y));
    }
}

void divu(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint32_t x = (uint32_t)*reg(cpu, rs(instruction));
    const uint32_t y = (uint32_t)*reg(cpu, rt(instruction));

    if (y == 0) { // Undefined behavior, do whatever
        cpu->lo = 0xFFFFFFFFFFFFFFFF;
        cpu->hi = signextend(x);
    } else { // Can't overflow
        cpu->lo = signextend(x / y);
        cpu->hi = signextend(x % y);
    }
}

void mfhi(cpu_t* cpu, const m_instruction_t* instruction) { // WARNING: Hazard https://n64brew.dev/wiki/MIPS_III_instructions
    *reg(cpu, rd(instruction)) = cpu->hi;
}

void mflo(cpu_t* cpu, const m_instruction_t* instruction) { // WARNING: Hazard https://n64brew.dev/wiki/MIPS_III_instructions
    *reg(cpu, rd(instruction)) = cpu->lo;
}

void mthi(cpu_t* cpu, const m_instruction_t* instruction) {
    cpu->hi = *reg(cpu, rs(instruction));
}

void mtlo(cpu_t* cpu, const m_instruction_t* instruction) {
    cpu->lo = *reg(cpu, rs(instruction));
}

void dmult(cpu_t* cpu, const m_instruction_t* instruction) {
    const __int128 x = (int64_t)*reg(cpu, rs(instruction));
    const __int128 y = (int64_t)*reg(cpu, rt(instruction));
    const __int128 result = x * y;

    cpu->lo = (uint64_t)result;
    cpu->hi = (uint64_t)((unsigned __int128)result >> 64);
}

void dmultu(cpu_t* cpu, const m_instruction_t* instruction) {
    const unsigned __int128 x = *reg(cpu, rs(instruction));
    const unsigned __int128 y = *reg(cpu, rt(instruction));
    const unsigned __int128 result = x * y;

    cpu->lo = (uint64_t)result;
    cpu->hi = (uint64_t)(result >> 64);
}

void ddiv(cpu_t* cpu, const m_instruction_t* instruction) {
    const int64_t x = (int64_t)*reg(cpu, rs(instruction));
    const int64_t y = (int64_t)*reg(cpu, rt(instruction));

    if (y == 0) { // Undefined behavior, do whatever
        cpu->lo = (x < 0) ? 1 : UINT64_MAX;
        cpu->hi = (uint64_t)x;
    } else if (x == INT64_MIN && y == -1) { // Overflow case
        cpu->lo = (uint64_t)INT64_MIN;
        cpu->hi = 0;
    } else {
        cpu->lo = (uint64_t)(x / y);
        cpu->hi = (uint64_t)(x % y);
    }
}

void ddivu(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint64_t x = *reg(cpu, rs(instruction));
    const uint64_t y = *reg(cpu, rt(instruction));

    if (y == 0) { // Undefined behavior, do whatever
        cpu->lo = UINT64_MAX;
        cpu->hi = x;
    } else { // Can't overflow
        cpu->lo = x / y;
        cpu->hi = x % y;
    }
}

uint8_t beq(cpu_t* cpu, const m_instruction_t* instruction) {
    if (*reg(cpu, rs(instruction)) == *reg(cpu, rt(instruction))) {
        cpu->pc = (cpu->next) + ((int16_t)off(instruction) << 2);
        return 1;
    }
    return 0;
}

uint8_t beql(cpu_t* cpu, const m_instruction_t* instruction) {
    if (*reg(cpu, rs(instruction)) == *reg(cpu, rt(instruction))) {
        cpu->pc = (cpu->next) + ((int16_t)off(instruction) << 2);
        return 1;
    }
    cpu->pc += 4;
    return 0;
}

void j(cpu_t* cpu, const m_instruction_t* instruction) {

}

// HELPERS =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

static inline uint64_t signextend(const uint32_t val) {
    return (uint64_t)(int64_t)(int32_t)val;
}

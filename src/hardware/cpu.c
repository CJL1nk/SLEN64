//
// Created by CJ on 6/17/26.
//

#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
                case 0b100000: add(cpu, instruction); printf("execute add : %lb\n", *instruction); break;
                case 0b100001: addu(cpu, instruction); break;
                case 0b100100: and(cpu, instruction); break;
                case 0b010000: mfhi(cpu, instruction); break;
                case 0b010010: mflo(cpu, instruction); break;
                case 0b010001: mthi(cpu, instruction); break;
                case 0b010011: mtlo(cpu, instruction); break;
                case 0b011000: mult(cpu, instruction); break;
                case 0b011001: multu(cpu, instruction); break;
                case 0b100010: sub(cpu, instruction); printf("execute sub : %lb\n", *instruction); break;
                case 0b100011: subu(cpu, instruction); break;
                case 0b100110: xor(cpu, instruction); break;
                case 0b011100: dmult(cpu, instruction); break;
                default: printf("Unimplemented funct: %d for opcode %d\n", funct(instruction), opcode(instruction));
            }
            break;
        }
        case 0b001000: addi(cpu, instruction); printf("execute addi : %lb\n", *instruction); break;
        case 0b001100: andi(cpu, instruction); break;
        case 0b001001: addiu(cpu, instruction); break;
        case 0b000100: branch = beq(cpu, instruction); printf("execute beq : %lb\n", *instruction); break;
        case 0b010100: branch = beql(cpu, instruction); printf("execute beql : %lb\n", *instruction); break;
        case 0b001110: xori(cpu, instruction); break;

        default: printf("Unimplemented opcode: %d\n", opcode(instruction));
    }

    if (branch) { // If branched, skip to next instruction in line, next fetch will make this update to the branched spot (expected with MIPS III)
        cpu->next += 4;
        return;
    }
    cpu->next = cpu->pc += 4;
    cpu->pc = cpu->next;
}

uint8_t* loadROM() {
    const int BUFFER_SIZE = 33554432;
    uint8_t* bytes = (uint8_t*)malloc(BUFFER_SIZE);

    FILE* file = fopen("../rom/zeldamajora.z64", "rb");

    size_t bytesRead = fread(bytes, 1, BUFFER_SIZE, file);

    fclose(file);

    return bytes;
}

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

m_register_t* reg_from(cpu_t* cpu, const uint8_t reg_idx) {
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
 * CPU operations
 * TODO: Fix BEQ and other instructions that need it
 * TODO: Verify correctness of all mult instructions
 */

void add(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg_from(cpu, rd(instruction)) = (int64_t)*reg_from(cpu, rs(instruction)) + (int64_t)*reg_from(cpu, rt(instruction)); // Cast for signed operations
}

void addi(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg_from(cpu, rt(instruction)) = (int64_t)*reg_from(cpu, rs(instruction)) + (int16_t)imm(instruction); // Cast for signed operations
}

void addiu(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg_from(cpu, rt(instruction)) = *reg_from(cpu, rs(instruction)) + imm(instruction);
}

void addu(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg_from(cpu, rd(instruction)) = *reg_from(cpu, rs(instruction)) + *reg_from(cpu, rt(instruction));
}


void and(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg_from(cpu, rd(instruction)) = *reg_from(cpu, rs(instruction)) & *reg_from(cpu, rt(instruction));
}

void andi(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg_from(cpu, rt(instruction)) = *reg_from(cpu, rs(instruction)) & imm(instruction);
}


uint8_t beq(cpu_t* cpu, const m_instruction_t* instruction) {
    if (*reg_from(cpu, rs(instruction)) == *reg_from(cpu, rt(instruction))) {
        cpu->pc = (cpu->next) + ((int16_t)off(instruction) << 2);
        return 1;
    }
    return 0;
}

uint8_t beql(cpu_t* cpu, const m_instruction_t* instruction) {
    if (*reg_from(cpu, rs(instruction)) == *reg_from(cpu, rt(instruction))) {
        cpu->pc = (cpu->next) + ((int16_t)off(instruction) << 2);
        return 1;
    } else {
        cpu->pc += 4;
        return 0;
    }
}

// TODO: These multiplications
void dmult(cpu_t* cpu, const m_instruction_t* instruction) {
    const __int128 x = *reg_from(cpu, rs(instruction));
    const __int128 y = *reg_from(cpu, rt(instruction));
    const __int128 result = x * y;

    cpu->lo = (__int128)(int64_t)result;
    cpu->hi = (__int128)(int64_t)(result >> 64);
}

void dmultu(cpu_t* cpu, const m_instruction_t* instruction) {
    const unsigned __int128 x = *reg_from(cpu, rs(instruction));
    const unsigned __int128 y = *reg_from(cpu, rt(instruction));
    const unsigned __int128 result = x * y;

    cpu->lo = (int64_t)result;
    cpu->hi = result >> 64;
}

void mfhi(cpu_t* cpu, const m_instruction_t* instruction) { // WARNING: Hazard https://n64brew.dev/wiki/MIPS_III_instructions
    *reg_from(cpu, rd(instruction)) = cpu->hi;
}

void mflo(cpu_t* cpu, const m_instruction_t* instruction) { // WARNING: Hazard https://n64brew.dev/wiki/MIPS_III_instructions
    *reg_from(cpu, rd(instruction)) = cpu->lo;
}

void mthi(cpu_t* cpu, const m_instruction_t* instruction) {
    cpu->hi = *reg_from(cpu, rt(instruction));
}

void mtlo(cpu_t* cpu, const m_instruction_t* instruction) {
    cpu->lo = *reg_from(cpu, rt(instruction));
}

// TODO: These multiplications also
void mult(cpu_t* cpu, const m_instruction_t* instruction) {
    const int64_t x = (int32_t)*reg_from(cpu, rs(instruction));
    const int64_t y = (int32_t)*reg_from(cpu, rt(instruction));
    const int64_t result = x * y;

    cpu->lo = (int64_t)(int32_t)result;
    cpu->hi = (int64_t)(int32_t)(result >> 32);
}

void multu(cpu_t* cpu, const m_instruction_t* instruction) {
    const uint64_t x = (uint32_t)*reg_from(cpu, rs(instruction));
    const uint64_t y = (uint32_t)*reg_from(cpu, rt(instruction));
    const uint64_t result = x * y;

    cpu->lo = (uint32_t)result;
    cpu->hi = result >> 32;
}

void sub(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg_from(cpu, rd(instruction)) = (int64_t)*reg_from(cpu, rs(instruction)) - (int64_t)*reg_from(cpu, rt(instruction)); // Cast for signed operations
}

void subu(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg_from(cpu, rd(instruction)) = *reg_from(cpu, rs(instruction)) - *reg_from(cpu, rt(instruction));
}


void xor(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg_from(cpu, rd(instruction)) = *reg_from(cpu, rs(instruction)) ^ *reg_from(cpu, rt(instruction));
}

void xori(cpu_t* cpu, const m_instruction_t* instruction) {
    *reg_from(cpu, rt(instruction)) = *reg_from(cpu, rs(instruction)) ^ imm(instruction);
}
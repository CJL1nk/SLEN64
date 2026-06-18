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
    cpu->rom = loadROM();

    cpu->instruction_cache = (uint8_t*) malloc(INSTRUCTION_CACHE_SIZE);
    cpu->data_cache = (uint8_t*) malloc(DATA_CACHE_SIZE);

    return cpu;
}

void execute(cpu_t* cpu, const m_instruction_t* instruction) {

    switch (opcode(instruction)) {
        case 0b000000: { // non-immediate basic arithmetic/logical
            uint8_t success = true;
            switch (funct(instruction)) {
                case 0b100000: add(cpu, instruction); break;
                case 0b100001: addu(cpu, instruction); break;
                case 0b100100: and(cpu, instruction); break;
                case 0b100010: sub(cpu, instruction); break;
                case 0b100011: subu(cpu, instruction); break;
                case 0b100110: xor(cpu, instruction); break;
                //default: printf("Unimplemented funct: %d\n for opcode %d\n", funct(instruction), opcode(instruction)); success = false;
            }

            if (success) {
                printf("Logical/arithmetic instruction successfully executed\n");
            }
            break;
        }
        case 0b001000: addi(cpu, instruction); break;
        case 0b001100: andi(cpu, instruction); break;
        case 0b001001: addiu(cpu, instruction); break;
        case 0b000100: beq(cpu, instruction); break;
        case 0b001110: xori(cpu, instruction); break;

        //default: printf("Unimplemented opcode: %d\n", opcode(instruction));
    }
}

uint8_t* loadROM() {
    const int BUFFER_SIZE = 33554432;
    uint8_t* bytes = (uint8_t*)malloc(BUFFER_SIZE);

    FILE* file = fopen("../rom/zeldamajora.z64", "rb");

    size_t bytesRead = fread(bytes, 1, BUFFER_SIZE, file);

    fclose(file);

    return bytes;
}

m_instruction_t fetch(cpu_t* cpu) {

    uint32_t instruction;
    memcpy(&instruction, &cpu->rom[cpu->pc], sizeof(instruction));
    cpu->pc += sizeof(instruction);

    return instruction;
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
    return &cpu->registers[reg_idx];
}

m_register_t* cop_reg_from(cpu_t* cpu, const uint8_t reg_idx) {
    return &cpu->cop0.registers[reg_idx];
}

/*
 * CPU operations
 * TODO: Fix BEQ and other instructions that need it
 */

void add(cpu_t* cpu, const m_instruction_t* instruction) {
    m_register_t* rdest = reg_from(cpu, rd(instruction));
    *rdest = (int64_t)*reg_from(cpu, rs(instruction)) + (int64_t)*reg_from(cpu, rt(instruction)); // Cast for signed operations
}

void addi(cpu_t* cpu, const m_instruction_t* instruction) {
    m_register_t* rtarget = reg_from(cpu, rt(instruction));
    *rtarget = (int64_t)*reg_from(cpu, rs(instruction)) + (int16_t)imm(instruction); // Cast for signed operations
}

void addiu(cpu_t* cpu, const m_instruction_t* instruction) {
    m_register_t* rtarget = reg_from(cpu, rt(instruction));
    *rtarget = *reg_from(cpu, rs(instruction)) + imm(instruction);
}

void addu(cpu_t* cpu, const m_instruction_t* instruction) {
    m_register_t* rdest = reg_from(cpu, rd(instruction));
    *rdest = *reg_from(cpu, rs(instruction)) + *reg_from(cpu, rt(instruction));
}


void and(cpu_t* cpu, const m_instruction_t* instruction) {
    m_register_t* rdest = reg_from(cpu, rd(instruction));
    *rdest = *reg_from(cpu, rs(instruction)) & *reg_from(cpu, rt(instruction));
}

void andi(cpu_t* cpu, const m_instruction_t* instruction) {
    m_register_t* rtarget = reg_from(cpu, rt(instruction));
    *rtarget = *reg_from(cpu, rs(instruction)) & imm(instruction);
}


void beq(cpu_t* cpu, const m_instruction_t* instruction) {
    if (*reg_from(cpu, rs(instruction)) == *reg_from(cpu, rt(instruction))) {
        cpu->pc += imm(instruction) + 4; // TODO: This is NOT accurate and should NOT do this
    }
}


void sub(cpu_t* cpu, const m_instruction_t* instruction) {
    m_register_t* rdest = reg_from(cpu, rd(instruction));
    *rdest = (int64_t)*reg_from(cpu, rs(instruction)) - (int64_t)*reg_from(cpu, rt(instruction)); // Cast for signed operations
}

void subu(cpu_t* cpu, const m_instruction_t* instruction) {
    m_register_t* rdest = reg_from(cpu, rd(instruction));
    *rdest = *reg_from(cpu, rs(instruction)) - *reg_from(cpu, rt(instruction));
}


void xor(cpu_t* cpu, const m_instruction_t* instruction) {
    m_register_t* rdest = reg_from(cpu, rd(instruction));
    *rdest = *reg_from(cpu, rs(instruction)) ^ *reg_from(cpu, rt(instruction));
}

void xori(cpu_t* cpu, const m_instruction_t* instruction) {
    m_register_t* rtarget = reg_from(cpu, rt(instruction));
    *rtarget = *reg_from(cpu, rs(instruction)) ^ imm(instruction);
}
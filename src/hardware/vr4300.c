//
// Created by CJ on 6/17/26.
//

#include "vr4300.h"

#include <stdio.h>
#include <stdlib.h>

vr4300_t* cpu_init() {

    vr4300_t* cpu = (vr4300_t*) malloc(sizeof(vr4300_t));

    cpu->pc = 0;
    cpu->next = 4;
    //cpu->rom = loadROM();

    cpu->instruction_cache = (uint8_t*) malloc(INSTRUCTION_CACHE_SIZE);
    cpu->data_cache = (uint8_t*) malloc(DATA_CACHE_SIZE);

    return cpu;
}

void cycle(vr4300_t* cpu) {

    // Get instruction from PC, increment next
    const m_instruction_t instruction = fetch(cpu);
    cpu->pc = cpu->next;
    cpu->next += 4;

    execute(cpu, &instruction);
}

void execute(vr4300_t* cpu, const m_instruction_t* instruction) {

    switch (opcode(instruction)) {
        case ALU_OPCODE: { // non-immediate basic arithmetic/logical
            switch (funct(instruction)) {
                case ADD_FUNCT:    add(cpu, instruction);    printf("add\n"); break;
                case ADDU_FUNCT:   addu(cpu, instruction);   break;
                case SUB_FUNCT:    sub(cpu, instruction);    printf("sub\n"); break;
                case SUBU_FUNCT:   subu(cpu, instruction);   break;
                case SLT_FUNCT:    slt(cpu, instruction);    break;
                case SLTU_FUNCT:   sltu(cpu, instruction);   break;
                case AND_FUNCT:    and(cpu, instruction);    break;
                case OR_FUNCT:     or(cpu, instruction);     break;
                case XOR_FUNCT:    xor(cpu, instruction);    break;
                case NOR_FUNCT:    nor(cpu, instruction);    break;
                case DADD_FUNCT:   dadd(cpu, instruction);   break;
                case DADDU_FUNCT:  daddu(cpu, instruction);  break;
                case DSUB_FUNCT:   dsub(cpu, instruction);   break;
                case DSUBU_FUNCT:  dsubu(cpu, instruction);  break;

                case SLL_FUNCT:    sll(cpu, instruction);    printf("sll\n"); break;
                case SRL_FUNCT:    srl(cpu, instruction);    break;
                case SRA_FUNCT:    sra(cpu, instruction);    break;
                case SLLV_FUNCT:   sllv(cpu, instruction);   break;
                case SRLV_FUNCT:   srlv(cpu, instruction);   break;
                case SRAV_FUNCT:   srav(cpu, instruction);   break;
                case DSLL_FUNCT:   dsll(cpu, instruction);   break;
                case DSRL_FUNCT:   dsrl(cpu, instruction);   break;
                case DSRA_FUNCT:   dsra(cpu, instruction);   break;
                case DSLLV_FUNCT:  dsllv(cpu, instruction);  break;
                case DSRLV_FUNCT:  dsrlv(cpu, instruction);  break;
                case DSRAV_FUNCT:  dsrav(cpu, instruction);  break;
                case DSLL32_FUNCT: dsll32(cpu, instruction); break;
                case DSRL32_FUNCT: dsrl32(cpu, instruction); break;
                case DSRA32_FUNCT: dsra32(cpu, instruction); break;

                case MULT_FUNCT:   mult(cpu, instruction);   break;
                case MULTU_FUNCT:  multu(cpu, instruction);  break;
                case DIV_FUNCT:    div_s(cpu, instruction);  break;
                case DIVU_FUNCT:   divu(cpu, instruction);   break;
                case MFHI_FUNCT:   mfhi(cpu, instruction);   break;
                case MFLO_FUNCT:   mflo(cpu, instruction);   break;
                case MTHI_FUNCT:   mthi(cpu, instruction);   break;
                case MTLO_FUNCT:   mtlo(cpu, instruction);   break;
                case DMULT_FUNCT:  dmult(cpu, instruction);  break;
                case DMULTU_FUNCT: dmultu(cpu, instruction); break;
                case DDIV_FUNCT:   ddiv(cpu, instruction);   break;
                case DDIVU_FUNCT:  ddivu(cpu, instruction);  break;

                case JR_FUNCT:     jr(cpu, instruction);     printf("jr\n"); break;
                case JALR_FUNCT:   jalr(cpu, instruction);   break;

                default: printf("Unimplemented funct: %d for opcode %d\n", funct(instruction), opcode(instruction));
            }
            break;
        }

        case ADDI_OPCODE:   addi(cpu, instruction);   break;
        case ADDIU_OPCODE:  addiu(cpu, instruction);  break;
        case SLTI_OPCODE:   slti(cpu, instruction);   break;
        case SLTIU_OPCODE:  sltiu(cpu, instruction);  break;
        case ANDI_OPCODE:   andi(cpu, instruction);   break;
        case ORI_OPCODE:    ori(cpu, instruction);    break;
        case XORI_OPCODE:   xori(cpu, instruction);   break;
        case DADDI_OPCODE:  daddi(cpu, instruction);  break;
        case DADDIU_OPCODE: daddiu(cpu, instruction); break;

        case J_OPCODE:      j(cpu, instruction);      break;
        case JAL_OPCODE:    jal(cpu, instruction);    printf("jal\n"); break;
        // JR and JALR have the ALU opcode, and are defined above with a funct

        case BEQ_OPCODE:    beq(cpu, instruction);    printf("beq\n"); break;
        case BNE_OPCODE:    bne(cpu, instruction);    break;
        case BLEZ_OPCODE:   blez(cpu, instruction);   break;
        case BRANCH_OPCODE: { // Some branch instructions contain a subop
            switch (subop(instruction)) {
                case BLTZ_SUBOP:   bltz(cpu, instruction);   break;
                case BGEZ_SUBOP:   bgez(cpu, instruction);   break;
                case BLTZAL_SUBOP: bltzal(cpu, instruction); break;
                case BGEZAL_SUBOP: bgezal(cpu, instruction); break;
                default: printf("Unimplemented subop: %d for opcode %d\n", subop(instruction), opcode(instruction));
            }
        }

        case BEQL_OPCODE:   beql(cpu, instruction);   break;


        default: printf("Unimplemented opcode: %d\n", opcode(instruction));
    }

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

m_instruction_t fetch(const vr4300_t* cpu) {
    //printf("Fetching instruction at address %ld\n", cpu->next/4);
    return cpu->rom[cpu->pc/4];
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

uint8_t subop(const m_instruction_t* instruction) {
    return (*instruction >> 16) & 0x1F0000;
}

uint16_t imm(const m_instruction_t* instruction) {
    return (*instruction) & 0xFFFF;
}

uint16_t off(const m_instruction_t* instruction) { // Same thing as imm, just renamed for code clarity
    return (*instruction) & 0xFFFF;
}

uint32_t target(const m_instruction_t* instruction) {
    return *instruction & 0x3FFFFFF; // 26 bits
}

m_register_t* reg(vr4300_t* cpu, const uint8_t reg_idx) {
    return &cpu->registers[reg_idx];
}

m_register_t* cop0_reg_from(vr4300_t* cpu, const uint8_t reg_idx) {
    return &cpu->cop0.registers[reg_idx];
}

m_register_t* cop1_reg_from(vr4300_t* cpu, const uint8_t reg_idx) {
    return &cpu->cop1.registers[reg_idx];
}

/*
 * CPU INSTRUCTIONS =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-
 * TODO: Handle overflows
 * TODO: Fix SUB and such as (INT32_MIN - 1) is undefined behavior. Same with double-word operations
 */

// ALU Immediate Instructions =-=-=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

void addi(vr4300_t* cpu, const m_instruction_t* instruction) {
    const int32_t result = (int32_t)*reg(cpu, rs(instruction)) + (int32_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = signextend(result);
}

void addiu(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint32_t result = (uint32_t)*reg(cpu, rs(instruction)) + (int32_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = signextend(result);
}

void slti(vr4300_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rs(instruction)) < (int32_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = result;
}

void sltiu(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rs(instruction)) < (uint64_t)(int64_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = result;
}

void andi(vr4300_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rt(instruction)) = *reg(cpu, rs(instruction)) & (uint64_t)imm(instruction);
}

void ori(vr4300_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rt(instruction)) = *reg(cpu, rs(instruction)) | (uint64_t)imm(instruction);
}

void xori(vr4300_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rt(instruction)) = *reg(cpu, rs(instruction)) ^ (uint64_t)imm(instruction);
}

// TODO: LUI

void daddi(vr4300_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rs(instruction)) + (int64_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = result;
}

void daddiu(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rs(instruction)) + (int64_t)(int16_t)imm(instruction);
    *reg(cpu, rt(instruction)) = result;
}

// ALU Three-operand Type Instructions =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

void add(vr4300_t* cpu, const m_instruction_t* instruction) {
    const int32_t result = (int32_t)*reg(cpu, rs(instruction)) + (int32_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = signextend(result);
}

void addu(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint32_t result = (uint32_t)*reg(cpu, rs(instruction)) + (uint32_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = signextend(result);
}

void sub(vr4300_t* cpu, const m_instruction_t* instruction) {
    const int32_t result = (int32_t)*reg(cpu, rs(instruction)) - (int32_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = signextend(result);
}

void subu(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint32_t result = (uint32_t)*reg(cpu, rs(instruction)) - (uint32_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = signextend(result);
}

void slt(vr4300_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = (int64_t)*reg(cpu, rs(instruction)) < (int64_t)*reg(cpu, rt(instruction));
}

void sltu(vr4300_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = *reg(cpu, rs(instruction)) < *reg(cpu, rt(instruction));
}

void and(vr4300_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = *reg(cpu, rs(instruction)) & *reg(cpu, rt(instruction));
}

void or(vr4300_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = *reg(cpu, rs(instruction)) | *reg(cpu, rt(instruction));
}

void xor(vr4300_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = *reg(cpu, rs(instruction)) ^ *reg(cpu, rt(instruction));
}

void nor(vr4300_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = ~(*reg(cpu, rs(instruction)) | *reg(cpu, rt(instruction)));
}

void dadd(vr4300_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rs(instruction)) + (int64_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = result;
}

void daddu(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rs(instruction)) + *reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = result;
}

void dsub(vr4300_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rs(instruction)) - (int64_t)*reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = result;
}

void dsubu(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rs(instruction)) - *reg(cpu, rt(instruction));
    *reg(cpu, rd(instruction)) = result;
}

// Shift Instructions =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-

// This stands for super lovely lady
// A reference to my girlfriend
void sll(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint32_t result = (uint32_t)*reg(cpu, rt(instruction)) << shamt(instruction);
    *reg(cpu, rd(instruction)) = signextend(result);
}

void srl(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint32_t result = (uint32_t)*reg(cpu, rt(instruction)) >> shamt(instruction);
    *reg(cpu, rd(instruction)) = signextend(result);
}

void sra(vr4300_t* cpu, const m_instruction_t* instruction) {
    const int32_t result = (int32_t)*reg(cpu, rt(instruction)) >> shamt(instruction);
    *reg(cpu, rd(instruction)) = signextend(result);
}

void sllv(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x1F;
    const uint32_t result = (uint32_t)*reg(cpu, rt(instruction)) << shift;
    *reg(cpu, rd(instruction)) = signextend(result);
}

void srlv(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x1F;
    const uint32_t result = (uint32_t)*reg(cpu, rt(instruction)) >> shift;
    *reg(cpu, rd(instruction)) = signextend(result);
}

void srav(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x1F;
    const int32_t result = (int32_t)*reg(cpu, rt(instruction)) >> shift;
    *reg(cpu, rd(instruction)) = signextend(result);
}

void dsll(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rt(instruction)) << shamt(instruction);
    *reg(cpu, rd(instruction)) = result;
}

void dsrl(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rt(instruction)) >> shamt(instruction);
    *reg(cpu, rd(instruction)) = result;
}

void dsra(vr4300_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rt(instruction)) >> shamt(instruction);
    *reg(cpu, rd(instruction)) = (uint64_t)result;
}

void dsllv(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x3F;
    const uint64_t result = *reg(cpu, rt(instruction)) << shift;
    *reg(cpu, rd(instruction)) = result;
}

void dsrlv(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x3F;
    const uint64_t result = *reg(cpu, rt(instruction)) >> shift;
    *reg(cpu, rd(instruction)) = result;
}

void dsrav(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint8_t shift = (uint8_t)*reg(cpu, rs(instruction)) & 0x3F;
    const int64_t result = (int64_t)*reg(cpu, rt(instruction)) >> shift;
    *reg(cpu, rd(instruction)) = (uint64_t)result;
}

void dsll32(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rt(instruction)) << (shamt(instruction) + 32);
    *reg(cpu, rd(instruction)) = result;
}

void dsrl32(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint64_t result = *reg(cpu, rt(instruction)) >> (shamt(instruction) + 32);
    *reg(cpu, rd(instruction)) = result;
}

void dsra32(vr4300_t* cpu, const m_instruction_t* instruction) {
    const int64_t result = (int64_t)*reg(cpu, rt(instruction)) >> (shamt(instruction) + 32);
    *reg(cpu, rd(instruction)) = (uint64_t)result;
}

// Multiply/Divide Instructions =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-

void mult(vr4300_t* cpu, const m_instruction_t* instruction) {
    const int64_t x = (int32_t)*reg(cpu, rs(instruction));
    const int64_t y = (int32_t)*reg(cpu, rt(instruction));
    const int64_t result = x * y;

    cpu->lo = signextend((uint32_t)result);
    cpu->hi = signextend((uint32_t)(result >> 32));
}

void multu(vr4300_t* cpu, const m_instruction_t* instruction) {
    const uint64_t x = (uint32_t)*reg(cpu, rs(instruction));
    const uint64_t y = (uint32_t)*reg(cpu, rt(instruction));
    const uint64_t result = x * y;

    cpu->lo = signextend((uint32_t)result);
    cpu->hi = signextend((uint32_t)(result >> 32));
}

void div_s(vr4300_t* cpu, const m_instruction_t* instruction) {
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

void divu(vr4300_t* cpu, const m_instruction_t* instruction) {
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

void mfhi(vr4300_t* cpu, const m_instruction_t* instruction) { // WARNING: Hazard https://n64brew.dev/wiki/MIPS_III_instructions
    *reg(cpu, rd(instruction)) = cpu->hi;
}

void mflo(vr4300_t* cpu, const m_instruction_t* instruction) { // WARNING: Hazard https://n64brew.dev/wiki/MIPS_III_instructions
    *reg(cpu, rd(instruction)) = cpu->lo;
}

void mthi(vr4300_t* cpu, const m_instruction_t* instruction) {
    cpu->hi = *reg(cpu, rs(instruction));
}

void mtlo(vr4300_t* cpu, const m_instruction_t* instruction) {
    cpu->lo = *reg(cpu, rs(instruction));
}

void dmult(vr4300_t* cpu, const m_instruction_t* instruction) {
    const __int128 x = (int64_t)*reg(cpu, rs(instruction));
    const __int128 y = (int64_t)*reg(cpu, rt(instruction));
    const __int128 result = x * y;

    cpu->lo = (uint64_t)result;
    cpu->hi = (uint64_t)((unsigned __int128)result >> 64);
}

void dmultu(vr4300_t* cpu, const m_instruction_t* instruction) {
    const unsigned __int128 x = *reg(cpu, rs(instruction));
    const unsigned __int128 y = *reg(cpu, rt(instruction));
    const unsigned __int128 result = x * y;

    cpu->lo = (uint64_t)result;
    cpu->hi = (uint64_t)(result >> 64);
}

void ddiv(vr4300_t* cpu, const m_instruction_t* instruction) {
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

void ddivu(vr4300_t* cpu, const m_instruction_t* instruction) {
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

// Jump Instructions =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

void j(vr4300_t* cpu, const m_instruction_t* instruction) {
    cpu->next = (cpu->pc & 0xF0000000) | (target(instruction) << 2);
}

void jal(vr4300_t* cpu, const m_instruction_t* instruction) {
    cpu->registers[31] = signextend(cpu->next);
    cpu->next = (cpu->pc & 0xF0000000) | (target(instruction) << 2);
}

void jr(vr4300_t* cpu, const m_instruction_t* instruction) {
    cpu->next = *reg(cpu, rs(instruction));
}

void jalr(vr4300_t* cpu, const m_instruction_t* instruction) {
    *reg(cpu, rd(instruction)) = signextend(cpu->next);
    cpu->next = *reg(cpu, rs(instruction));
}

// Branch Instructions =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

void beq(vr4300_t* cpu, const m_instruction_t* instruction) {
    if (*reg(cpu, rs(instruction)) == *reg(cpu, rt(instruction))) {
        cpu->next = (cpu->pc) + ((int16_t)off(instruction) << 2);
    }
}

void bne(vr4300_t* cpu, const m_instruction_t* instruction) {
    if (*reg(cpu, rs(instruction)) != *reg(cpu, rt(instruction))) {
        cpu->next = (cpu->pc) + ((int16_t)off(instruction) << 2);
    }
}

void blez(vr4300_t* cpu, const m_instruction_t* instruction) {
    if ((int64_t)*reg(cpu, rs(instruction)) <= 0) {
        cpu->next = (cpu->pc) + ((int16_t)off(instruction) << 2);
    }
}

void bgtz(vr4300_t* cpu, const m_instruction_t* instruction) {
    if ((int64_t)*reg(cpu, rs(instruction)) > 0) {
        cpu->next = (cpu->pc) + ((int16_t)off(instruction) << 2);
    }
}

void beql(vr4300_t* cpu, const m_instruction_t* instruction) {
    if (*reg(cpu, rs(instruction)) == *reg(cpu, rt(instruction))) {
        cpu->pc = (cpu->next) + ((int16_t)off(instruction) << 2);
    }
    cpu->pc += 4;
}

void bltz(vr4300_t* cpu, const m_instruction_t* instruction) {
    if ((int64_t)*reg(cpu, rs(instruction)) < 0) {
        cpu->next = (cpu->pc) + ((int16_t)off(instruction) << 2);
    }
}

void bgez(vr4300_t* cpu, const m_instruction_t* instruction) {
    if ((int64_t)*reg(cpu, rs(instruction)) >= 0) {
        cpu->next = (cpu->pc) + ((int16_t)off(instruction) << 2);
    }
}

void bltzal(vr4300_t* cpu, const m_instruction_t* instruction) {
    cpu->registers[31] = signextend(cpu->next);
    if ((int64_t)*reg(cpu, rs(instruction)) < 0) {
        cpu->next = (cpu->pc) + ((int16_t)off(instruction) << 2);
    }
}

void bgezal(vr4300_t* cpu, const m_instruction_t* instruction) {
    cpu->registers[31] = signextend(cpu->next);
    if ((int64_t)*reg(cpu, rs(instruction)) >= 0) {
        cpu->next = (cpu->pc) + ((int16_t)off(instruction) << 2);
    }
}

// HELPERS =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

m_instruction_t create_instruction
(const uint32_t op, const uint32_t rs, const uint32_t rt, const uint32_t rd, const uint32_t shamt, const uint32_t imm, const uint32_t target, const uint32_t funct, uint32_t subop)
{
    m_instruction_t instruction = 0;

    if (op != NONE) {
        instruction |= (op & 0x3F) << 26; // 6 bits
    }
    if (rs != NONE) {
        instruction |= (rs & 0x1F) << 21; // 5 bits
    }
    if (rt != NONE) {
        instruction |= (rt & 0x1F) << 16; // 5 bits
    }
    if (rd != NONE) {
        instruction |= (rd & 0x1F) << 11; // 5 bits
    }
    if (shamt != NONE) {
        instruction |= (shamt & 0x1F) << 6; // 5 bits
    }
    if (imm != NONE) {
        instruction |= imm & 0xFFFF;
    }
    if (target != NONE) {
        instruction |= target & 0x3FFFFFF;
    }
    if (funct != NONE) {
        instruction |= funct & 0x3F;
    }
    if (subop != NONE) {
        instruction |= (subop << 16) & 0x1F0000;
    }

    return instruction;
}

static inline uint64_t signextend(const uint32_t val) {
    return (uint64_t)(int64_t)(int32_t)val;
}

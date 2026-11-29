//
// Created by CJ on 6/17/26.
//

#include "./hardware/cpu.h"

#include <stdlib.h>
#include <stdio.h>

int main() {
    cpu_t* cpu = cpu_init();

    m_instruction_t* instructions = (m_instruction_t*) malloc(1024 * sizeof(m_instruction_t));
    cpu->rom = instructions;

    R1 = 0;
    R2 = 1;
    R3 = 2;

    const m_instruction_t add_inst = create_instruction(0, 1, 2, 1, NONE, NONE, ADD_FUNCT);
    const m_instruction_t sub_inst = create_instruction(0, 1, 2, 1, NONE, NONE, SUB_FUNCT);
    const m_instruction_t beq_inst = create_instruction(BEQ_OPCODE, 1, 3, NONE, NONE, 5, NONE); // Branch forward 5

    instructions[0] = add_inst;
    instructions[1] = add_inst;
    instructions[2] = add_inst;
    instructions[3] = sub_inst;
    instructions[4] = beq_inst;
    instructions[5] = sub_inst; // SHOULD EXECUTE
    instructions[6] = sub_inst;
    instructions[7] = sub_inst;
    instructions[8] = sub_inst;
    instructions[9] = sub_inst;
    instructions[10] = add_inst; // THIS SHOULD SKIP?? BUG??
    instructions[11] = add_inst;


    for (int i = 0; i < 11; i++) {
        m_instruction_t instruction = fetch(cpu);
        if (instruction == 0) break;
        execute(cpu, &instruction);
    }

    printf("%ld\n", R1);


    /*m_register_t* r0 = reg_from(cpu, 0);
    m_register_t* r1 = reg_from(cpu, 1);

    *r0 = 0xFFFFFFFFFFFFFFFF;
    *r1 = 0xFFFFFFFFFFFFFFFF;

    const m_instruction_t instruction = 0b0000'0000'0000'0001'0000'0000'0001'1100;

    execute(cpu, &instruction);

    printf("%lb %lb\n", cpu->hi, cpu->lo);*/

    free(cpu);
}
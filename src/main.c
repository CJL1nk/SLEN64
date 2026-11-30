//
// Created by CJ on 6/17/26.
//

#include "./hardware/vr4300.h"

#include <stdlib.h>
#include <stdio.h>

int main() {
    vr4300_t* cpu = cpu_init();

    m_instruction_t* instructions = (m_instruction_t*) malloc(10 * sizeof(m_instruction_t));
    cpu->rom = instructions;

    R1 = 0;
    R2 = 1;
    R3 = 2;

    const m_instruction_t add_inst =  create_instruction(ALU_OPCODE, 1, 2, 1, NONE, NONE, NONE, ADD_FUNCT, NONE);
    const m_instruction_t sub_inst =  create_instruction(ALU_OPCODE, 1, 2, 1, NONE, NONE, NONE, SUB_FUNCT, NONE);
    const m_instruction_t beq_inst =  create_instruction(BEQ_OPCODE, 1, 3, NONE, NONE, 5, NONE, NONE, NONE); // Branch forward 5
    const m_instruction_t jal_inst =  create_instruction(JAL_OPCODE, NONE, NONE, NONE, NONE, NONE, 6, NONE, NONE);
    const m_instruction_t jal2_inst = create_instruction(JAL_OPCODE, NONE, NONE, NONE, NONE, NONE, 8, NONE, NONE);
    const m_instruction_t jr_inst  =  create_instruction(JR_OPCODE, 31, NONE, NONE, NONE, NONE, NONE, JR_FUNCT, NONE);
    const m_instruction_t sll_inst =  create_instruction(ALU_OPCODE, 0, 0, 0, 0, NONE, NONE, SLL_FUNCT, NONE);

    instructions[0] = add_inst;
    instructions[1] = jal_inst;
    instructions[2] = sub_inst; // SHOULD EXECUTE
    instructions[3] = add_inst;
    instructions[4] = jal2_inst;
    instructions[5] = sll_inst; // NOP
    instructions[6] = jr_inst;
    instructions[7] = add_inst;
    instructions[8] = add_inst;
    instructions[9] = add_inst;
    // R1 should be 4 after this

    for (int i = 0; i < 10; i++) {
        cycle(cpu);
    }

    printf("%ld\n", R1);

    free(cpu);
}
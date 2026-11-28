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

    cpu->registers[5] = 3;
    cpu->registers[6] = 5;
    cpu->registers[7] = 5;

    j(cpu, nullptr);

    const m_instruction_t add_inst = 0b0000'0000'1010'0110'0000'0000'0010'0000;
    const m_instruction_t addi_inst = 0b0010'0000'1100'0001'0000'0000'1001'0001;
    const m_instruction_t sub_inst = 0b0000'0000'1010'0110'0010'1000'0010'0010;
    const m_instruction_t beql_inst = 0b0101'0000'1100'0111'0000'0000'0000'0101;

    j(cpu, nullptr);

    instructions[0] = add_inst;
    instructions[1] = add_inst;
    instructions[2] = add_inst;
    instructions[3] = beql_inst;
    instructions[4] = sub_inst;
    instructions[5] = sub_inst;
    instructions[6] = sub_inst;
    instructions[7] = sub_inst;
    instructions[8] = sub_inst;
    instructions[9] = add_inst;
    instructions[10] = addi_inst;


    for (int i = 0; i < 11; i++) {
        m_instruction_t instruction = fetch(cpu);
        if (instruction == 0) break;
        execute(cpu, &instruction);
    }

    printf("%ld\n", cpu->registers[0]);
    printf("%ld\n", cpu->registers[5]);


    /*m_register_t* r0 = reg_from(cpu, 0);
    m_register_t* r1 = reg_from(cpu, 1);

    *r0 = 0xFFFFFFFFFFFFFFFF;
    *r1 = 0xFFFFFFFFFFFFFFFF;

    const m_instruction_t instruction = 0b0000'0000'0000'0001'0000'0000'0001'1100;

    execute(cpu, &instruction);

    printf("%lb %lb\n", cpu->hi, cpu->lo);*/

    free(cpu);
}
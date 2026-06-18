//
// Created by CJ on 6/17/26.
//

#include "./hardware/cpu.h"

#include <stdlib.h>
#include <stdio.h>

int main() {
    cpu_t* cpu = cpu_init();

    cpu->registers[5] = 3;
    cpu->registers[6] = 5;

    const m_instruction_t add_inst = 0b0000'0000'1010'0110'0000'0000'0010'0000;
    const m_instruction_t addi_inst = 0b0010'0000'1100'0001'0000'0000'1001'0001;
    const m_instruction_t addiu_inst = 0b0010'0100'1100'0010'0000'0000'1001'1101;
    const m_instruction_t and_inst = 0b0000'0000'1010'0110'0010'0000'0010'0100;
    const m_instruction_t sub_inst = 0b0000'0000'1010'0110'0010'1000'0010'0010;

    execute(cpu, &add_inst);
    execute(cpu, &addi_inst);
    execute(cpu, &addiu_inst);
    execute(cpu, &and_inst);
    execute(cpu, &sub_inst);

    printf("%lu\n", *reg_from(cpu, 0));
    printf("%lu\n", *reg_from(cpu, 1));
    printf("%lu\n", *reg_from(cpu, 2));
    printf("%lu\n", *reg_from(cpu, 4));
    printf("%ld\n", (int64_t)*reg_from(cpu, 5));

    free(cpu);
}
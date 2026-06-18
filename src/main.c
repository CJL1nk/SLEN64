//
// Created by CJ on 6/17/26.
//

#include "./hardware/cpu.h"

#include <stdlib.h>
#include <stdio.h>

int main() {
    cpu_t* cpu = cpu_init();

    while (true) {
        m_instruction_t instruction = fetch(cpu);
        execute(cpu, &instruction);
    }

    printf("%lu\n", *reg_from(cpu, 0));
    printf("%lu\n", *reg_from(cpu, 1));
    printf("%lu\n", *reg_from(cpu, 2));
    printf("%lu\n", *reg_from(cpu, 4));
    printf("%ld\n", (int64_t)*reg_from(cpu, 5));

    free(cpu);
}
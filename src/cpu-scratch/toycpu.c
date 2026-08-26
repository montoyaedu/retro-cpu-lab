#include <string.h>
#include "toycpu.h"
#include "../logic/gates.h"

void toycpu_reset(toycpu_t *cpu) {
    memset(cpu, 0, sizeof(*cpu));
}

void toycpu_load_program(toycpu_t *cpu, const uint8_t (*instrs)[2], size_t count) {
    for (size_t i = 0; i < count && i < PROG_SIZE; i++) {
        cpu->program[i][0] = instrs[i][0];
        cpu->program[i][1] = instrs[i][1];
    }
}

static uint8_t add_via_gates(uint8_t a, uint8_t b) {
    /* Qui e' dove la CPU "tocca il metallo": l'addizione non usa il `+` di
     * C, passa per l'adder a 8 bit costruito da NAND gate in src/logic/. */
    adder8_out_t r = adder8(a, b, 0);
    return r.sum;
}

void toycpu_run(toycpu_t *cpu, int max_steps) {
    for (int step = 0; step < max_steps && !cpu->halted; step++) {
        uint8_t opcode = cpu->program[cpu->pc][0];
        uint8_t operand = cpu->program[cpu->pc][1];
        uint8_t next_pc = (uint8_t)(cpu->pc + 1);

        switch (opcode) {
        case OP_LOAD_IMM:
            cpu->acc = operand;
            break;
        case OP_LOAD_MEM:
            cpu->acc = cpu->data[operand];
            break;
        case OP_STORE:
            cpu->data[operand] = cpu->acc;
            break;
        case OP_ADD_IMM:
            cpu->acc = add_via_gates(cpu->acc, operand);
            break;
        case OP_ADD_MEM:
            cpu->acc = add_via_gates(cpu->acc, cpu->data[operand]);
            break;
        case OP_JMP:
            next_pc = operand;
            break;
        case OP_JZ:
            if (cpu->acc == 0) next_pc = operand;
            break;
        case OP_HALT:
            cpu->halted = 1;
            break;
        default:
            cpu->halted = 1; /* opcode sconosciuto: ci fermiamo, non esplodiamo */
            break;
        }

        cpu->pc = next_pc;
    }
}

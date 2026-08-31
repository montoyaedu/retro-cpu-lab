/*
 * cpu.c — implementazione dello scheletro. Solo una manciata di opcode reali
 * (abbastanza per far girare un piccolo programma di test), il resto e'
 * lasciato come esercizio: aggiungi un `case` alla volta in cpu6502_step,
 * verificane il comportamento con un test dedicato in main_test.c, e
 * confrontalo con una reference (es. https://www.masswerk.at/6502/6502_instruction_set.html
 * per la semantica di ogni istruzione).
 */
#include <string.h>
#include "cpu.h"

void cpu6502_reset(cpu6502_t *cpu) {
    memset(cpu, 0, sizeof(*cpu));
    cpu->sp = 0xFD;         /* valore tipico dopo reset su hardware vero */
    cpu->p.byte = 0x24;     /* interrupt disable set, bit unused sempre a 1 */
    /* Su hardware vero il PC viene letto dal reset vector a 0xFFFC/0xFFFD.
     * Qui lo lasciamo a 0 e sara' il chiamante (main_test.c) a impostarlo
     * esplicitamente dopo aver caricato il programma, per semplicita'. */
    cpu->pc = 0x0000;
}

void cpu6502_load(cpu6502_t *cpu, uint16_t addr, const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        cpu->mem[(uint16_t)(addr + i)] = data[i];
    }
}

static uint8_t fetch8(cpu6502_t *cpu) {
    return cpu->mem[cpu->pc++];
}

static uint16_t fetch16(cpu6502_t *cpu) {
    uint16_t lo = fetch8(cpu);
    uint16_t hi = fetch8(cpu);
    return (uint16_t)(lo | (hi << 8));
}

static void set_zn(cpu6502_t *cpu, uint8_t value) {
    cpu->p.flags.z = (value == 0);
    cpu->p.flags.n = (value & 0x80) != 0;
}

int cpu6502_step(cpu6502_t *cpu) {
    uint8_t opcode = fetch8(cpu);

    switch (opcode) {
    case 0xEA: /* NOP */
        return 2;

    case 0xA9: { /* LDA #imm */
        uint8_t v = fetch8(cpu);
        cpu->a = v;
        set_zn(cpu, cpu->a);
        return 2;
    }

    case 0xA2: { /* LDX #imm */
        cpu->x = fetch8(cpu);
        set_zn(cpu, cpu->x);
        return 2;
    }

    case 0xA5: { /* LDA zp */
        uint8_t addr = fetch8(cpu);
        cpu->a = cpu->mem[addr];
        set_zn(cpu, cpu->a);
        return 3;
    }

    case 0x85: { /* STA zp */
        uint8_t addr = fetch8(cpu);
        cpu->mem[addr] = cpu->a;
        return 3;
    }

    case 0xAA: /* TAX */
        cpu->x = cpu->a;
        set_zn(cpu, cpu->x);
        return 2;

    case 0xE8: { /* INX */
        cpu->x = (uint8_t)(cpu->x + 1);
        set_zn(cpu, cpu->x);
        return 2;
    }

    case 0xCA: { /* DEX */
        cpu->x = (uint8_t)(cpu->x - 1);
        set_zn(cpu, cpu->x);
        return 2;
    }

    case 0x18: /* CLC */
        cpu->p.flags.c = 0;
        return 2;

    case 0x69: { /* ADC #imm — niente decimal mode, solo binario */
        uint8_t v = fetch8(cpu);
        uint16_t result = (uint16_t)cpu->a + v + cpu->p.flags.c;
        cpu->p.flags.c = result > 0xFF;
        /* overflow: i due operandi hanno lo stesso segno ma il risultato no */
        cpu->p.flags.v = (~(cpu->a ^ v) & (cpu->a ^ result) & 0x80) != 0;
        cpu->a = (uint8_t)result;
        set_zn(cpu, cpu->a);
        return 2;
    }

    case 0x4C: { /* JMP abs */
        uint16_t addr = fetch16(cpu);
        cpu->pc = addr;
        return 3;
    }

    case 0xD0: { /* BNE rel */
        int8_t offset = (int8_t)fetch8(cpu);
        if (!cpu->p.flags.z) {
            uint16_t old_pc = cpu->pc;
            cpu->pc = (uint16_t)(cpu->pc + offset);
            return ((old_pc ^ cpu->pc) & 0xFF00) ? 4 : 3;
        }
        return 2;
    }

    case 0x00: /* BRK — qui lo trattiamo come "stop", niente vettore IRQ */
        cpu->p.flags.b = 1;
        return 7;

    default:
        /* Opcode non ancora implementato: da qui parte l'esercizio. */
        return -1;
    }
}

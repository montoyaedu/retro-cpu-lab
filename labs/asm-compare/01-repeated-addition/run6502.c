#include <stdio.h>
#include <stdlib.h>
#include "../../../src/emulators/mos6502/cpu.h"

static const char *mnemonic(uint8_t opcode) {
    switch (opcode) {
    case 0xA9: return "LDA #";
    case 0xA2: return "LDX #";
    case 0x18: return "CLC";
    case 0x69: return "ADC #";
    case 0xCA: return "DEX";
    case 0xD0: return "BNE";
    case 0x85: return "STA zp";
    case 0x00: return "BRK";
    default: return "?";
    }
}

static size_t read_program(const char *path, uint8_t *buffer, size_t capacity) {
    FILE *file = fopen(path, "rb");
    if (!file) {
        perror(path);
        exit(1);
    }
    size_t size = fread(buffer, 1, capacity, file);
    int extra = fgetc(file);
    if (ferror(file) || extra != EOF) {
        fprintf(stderr, "programma troppo grande o errore di lettura: %s\n", path);
        fclose(file);
        exit(1);
    }
    fclose(file);
    return size;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "uso: %s programma.bin\n", argv[0]);
        return 2;
    }

    cpu6502_t cpu;
    uint8_t program[0x1000];
    size_t size = read_program(argv[1], program, sizeof(program));
    cpu6502_reset(&cpu);
    cpu6502_load(&cpu, 0x0600, program, size);
    cpu.pc = 0x0600;

    puts("\n6502 trace (stato prima dell'istruzione)");
    puts("PC    OP  MNEM   A  X  P");
    int instructions = 0;
    int cycles = 0;
    while (!cpu.p.flags.b && instructions < 100) {
        uint8_t opcode = cpu.mem[cpu.pc];
        printf("%04X  %02X  %-6s %02X %02X %02X\n",
               cpu.pc, opcode, mnemonic(opcode), cpu.a, cpu.x, cpu.p.byte);
        int used = cpu6502_step(&cpu);
        if (used < 0) {
            fprintf(stderr, "opcode %02X non implementato\n", opcode);
            return 1;
        }
        cycles += used;
        instructions++;
    }

    printf("risultato: A=%02X X=%02X [$0010]=%02X, %d istruzioni, %d cicli\n",
           cpu.a, cpu.x, cpu.mem[0x10], instructions, cycles);
    return cpu.p.flags.b && cpu.mem[0x10] == 12 ? 0 : 1;
}

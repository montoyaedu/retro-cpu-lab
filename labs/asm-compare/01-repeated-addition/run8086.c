#include <stdio.h>
#include <stdlib.h>
#include "../../../src/emulators/i8086/cpu.h"

static const char *mnemonic(uint8_t opcode) {
    switch (opcode) {
    case 0xB0: return "MOV AL,imm8";
    case 0xB9: return "MOV CX,imm16";
    case 0x04: return "ADD AL,imm8";
    case 0x49: return "DEC CX";
    case 0x75: return "JNZ rel8";
    case 0xA2: return "MOV moffs8,AL";
    case 0xF4: return "HLT";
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

    static cpu8086_t cpu;
    static uint8_t program[0x10000];
    size_t size = read_program(argv[1], program, sizeof(program));
    cpu8086_reset(&cpu);
    cpu8086_load(&cpu, 0, program, size);

    puts("\n8086 trace (stato prima dell'istruzione)");
    puts("CS:IP      OP  MNEM            AX   CX   FLAGS");
    int instructions = 0;
    while (!cpu.halted && instructions < 100) {
        uint32_t address = seg_to_phys(cpu.cs, cpu.ip);
        uint8_t opcode = cpu.mem[address];
        printf("%04X:%04X  %02X  %-15s %04X %04X %04X\n",
               cpu.cs, cpu.ip, opcode, mnemonic(opcode),
               cpu.r_ax.ax, cpu.r_cx.cx, cpu.flags);
        if (cpu8086_step(&cpu) < 0) {
            fprintf(stderr, "opcode %02X non implementato\n", opcode);
            return 1;
        }
        instructions++;
    }

    printf("risultato: AL=%02X CX=%04X [DS:0010]=%02X, %d istruzioni\n",
           cpu.r_ax.al, cpu.r_cx.cx, cpu.mem[seg_to_phys(cpu.ds, 0x10)],
           instructions);
    return cpu.halted && cpu.mem[seg_to_phys(cpu.ds, 0x10)] == 12 ? 0 : 1;
}

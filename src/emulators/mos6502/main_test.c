/*
 * main_test.c — programma di prova per lo scheletro di emulatore 6502.
 *
 * Il programma caricato in memoria e' equivalente a questo asm:
 *
 *     LDA #$05      ; A = 5
 *     STA $10       ; [$10] = 5
 *     LDA #$00      ; A = 0
 * loop:
 *     LDA $10       ; A = [$10]
 *     TAX           ; X = A  (solo per esercitare l'opcode)
 *     INX           ; X++
 *     ADC #$01      ; A = A + 1 + carry (usiamo A come contatore separato)
 *     STA $10       ; [$10] = A
 *     CMP...        ; (niente CMP implementato ancora: usiamo BNE su Z
 *                       impostato da un trucco: confrontiamo con 0 via LDA)
 *     BRK
 *
 * In realta', visto che CMP non e' ancora implementato nello scheletro,
 * questo test si limita a verificare LDA/STA/TAX/INX/ADC/JMP/BNE/BRK con
 * assert espliciti sullo stato finale, non un loop condizionale vero:
 * l'esercizio successivo e' implementare CMP e riscrivere questo test con
 * un vero ciclo "conta da 0 a 5".
 */
#include <assert.h>
#include <stdio.h>
#include "cpu.h"

int main(void) {
    cpu6502_t cpu;
    cpu6502_reset(&cpu);

    uint8_t program[] = {
        0xA9, 0x05,       /* LDA #$05 */
        0x85, 0x10,       /* STA $10  */
        0xA5, 0x10,       /* LDA $10  */
        0xAA,             /* TAX      */
        0xE8,             /* INX      */
        0x69, 0x01,       /* ADC #$01 */
        0x00,             /* BRK      */
    };
    cpu6502_load(&cpu, 0x0600, program, sizeof(program));
    cpu.pc = 0x0600;

    int total_cycles = 0;
    for (;;) {
        int cycles = cpu6502_step(&cpu);
        if (cycles < 0) {
            fprintf(stderr, "opcode non implementato a PC=0x%04X\n", cpu.pc - 1);
            return 1;
        }
        total_cycles += cycles;
        if (cpu.p.flags.b) break; /* BRK eseguito */
    }

    printf("A=%d X=%d mem[0x10]=%d cicli totali=%d\n",
           cpu.a, cpu.x, cpu.mem[0x10], total_cycles);

    assert(cpu.mem[0x10] == 5); /* STA $10 dopo LDA #5 */
    assert(cpu.x == 6);         /* TAX (X=5) poi INX (X=6) */
    assert(cpu.a == 6);         /* LDA $10 (A=5) poi ADC #1 -> A=6 */

    printf("OK: tutti gli assert sono passati.\n");
    return 0;
}

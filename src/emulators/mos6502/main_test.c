/* Programma reale minimo: 3 * 4 mediante somme ripetute. */
#include <assert.h>
#include <stdio.h>
#include "cpu.h"

int main(void) {
    cpu6502_t cpu;
    cpu6502_reset(&cpu);

    const uint8_t program[] = {
        0xA9, 0x00,       /* LDA #$00 */
        0xA2, 0x04,       /* LDX #$04 */
        0x18,             /* loop: CLC */
        0x69, 0x03,       /* ADC #$03 */
        0xCA,             /* DEX      */
        0xD0, 0xFA,       /* BNE loop */
        0x85, 0x10,       /* STA $10  */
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

    printf("6502: A=%d X=%d mem[0x10]=%d cicli totali=%d\n",
           cpu.a, cpu.x, cpu.mem[0x10], total_cycles);

    assert(cpu.mem[0x10] == 12);
    assert(cpu.x == 0);
    assert(cpu.a == 12);
    assert(total_cycles == 49);

    printf("OK: tutti gli assert sono passati.\n");
    return 0;
}

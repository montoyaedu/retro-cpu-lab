#include <assert.h>
#include <stdio.h>
#include "cpu.h"

int main(void) {
    cpu8086_t cpu;
    cpu8086_reset(&cpu);

    const uint8_t program[] = {
        0xB0, 0x00,             /* MOV AL, 0 */
        0xB9, 0x04, 0x00,       /* MOV CX, 4 */
        0x04, 0x03,             /* loop: ADD AL, 3 */
        0x49,                   /* DEC CX */
        0x75, 0xFB,             /* JNZ loop */
        0xA2, 0x10, 0x00,       /* MOV [0010h], AL */
        0xF4,                   /* HLT */
    };
    cpu8086_load(&cpu, 0, program, sizeof(program));

    int steps = 0;
    while (!cpu.halted) {
        int bytes = cpu8086_step(&cpu);
        if (bytes < 0) {
            fprintf(stderr, "opcode non implementato a CS:IP=%04X:%04X\n",
                    cpu.cs, cpu.ip);
            return 1;
        }
        steps++;
        if (steps > 100) return 1;
    }

    printf("8086: AL=%u CX=%u mem[0x10]=%u istruzioni=%d\n",
           cpu.r_ax.al, cpu.r_cx.cx, cpu.mem[0x10], steps);
    assert(cpu.r_ax.al == 12);
    assert(cpu.r_cx.cx == 0);
    assert(cpu.mem[0x10] == 12);
    assert((cpu.flags & CPU8086_ZF) != 0);
    assert(steps == 16);

    printf("OK: tutti gli assert sono passati.\n");
    return 0;
}

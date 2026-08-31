#include <string.h>
#include "cpu.h"

static void set_flag(cpu8086_t *cpu, uint16_t flag, int value) {
    if (value) cpu->flags |= flag;
    else cpu->flags &= (uint16_t)~flag;
}

static int even_parity(uint8_t value) {
    value ^= (uint8_t)(value >> 4);
    value ^= (uint8_t)(value >> 2);
    value ^= (uint8_t)(value >> 1);
    return (value & 1) == 0;
}

static void set_szp8(cpu8086_t *cpu, uint8_t value) {
    set_flag(cpu, CPU8086_ZF, value == 0);
    set_flag(cpu, CPU8086_SF, (value & 0x80) != 0);
    set_flag(cpu, CPU8086_PF, even_parity(value));
}

static void set_szp16(cpu8086_t *cpu, uint16_t value) {
    set_flag(cpu, CPU8086_ZF, value == 0);
    set_flag(cpu, CPU8086_SF, (value & 0x8000) != 0);
    set_flag(cpu, CPU8086_PF, even_parity((uint8_t)value));
}

void cpu8086_reset(cpu8086_t *cpu) {
    memset(cpu, 0, sizeof(*cpu));
    cpu->flags = 0x0002; /* bit 1 e' sempre 1 sull'8086 */
}

void cpu8086_load(cpu8086_t *cpu, uint32_t phys_addr,
                  const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        cpu->mem[(phys_addr + i) & 0xFFFFF] = data[i];
    }
}

static uint8_t fetch8(cpu8086_t *cpu) {
    uint8_t value = cpu->mem[seg_to_phys(cpu->cs, cpu->ip)];
    cpu->ip = (uint16_t)(cpu->ip + 1);
    return value;
}

static uint16_t fetch16(cpu8086_t *cpu) {
    uint16_t lo = fetch8(cpu);
    uint16_t hi = fetch8(cpu);
    return (uint16_t)(lo | (hi << 8));
}

int cpu8086_step(cpu8086_t *cpu) {
    uint16_t start_ip = cpu->ip;
    uint8_t opcode = fetch8(cpu);

    switch (opcode) {
    case 0xB0: /* MOV AL, imm8 */
        cpu->r_ax.al = fetch8(cpu);
        return 2;

    case 0xB9: /* MOV CX, imm16 */
        cpu->r_cx.cx = fetch16(cpu);
        return 3;

    case 0x04: { /* ADD AL, imm8 */
        uint8_t left = cpu->r_ax.al;
        uint8_t right = fetch8(cpu);
        uint16_t wide = (uint16_t)left + right;
        uint8_t result = (uint8_t)wide;
        set_flag(cpu, CPU8086_CF, wide > 0xFF);
        set_flag(cpu, CPU8086_AF, ((left ^ right ^ result) & 0x10) != 0);
        set_flag(cpu, CPU8086_OF,
                 (~(left ^ right) & (left ^ result) & 0x80) != 0);
        cpu->r_ax.al = result;
        set_szp8(cpu, result);
        return 2;
    }

    case 0x49: { /* DEC CX: aggiorna i flag tranne CF */
        uint16_t old = cpu->r_cx.cx;
        uint16_t result = (uint16_t)(old - 1);
        cpu->r_cx.cx = result;
        set_flag(cpu, CPU8086_AF, (old & 0x000F) == 0);
        set_flag(cpu, CPU8086_OF, old == 0x8000);
        set_szp16(cpu, result);
        return 1;
    }

    case 0x75: { /* JNZ rel8 */
        int8_t displacement = (int8_t)fetch8(cpu);
        if ((cpu->flags & CPU8086_ZF) == 0) {
            cpu->ip = (uint16_t)(cpu->ip + displacement);
        }
        return 2;
    }

    case 0xA2: { /* MOV moffs8, AL; segmento predefinito DS */
        uint16_t offset = fetch16(cpu);
        cpu->mem[seg_to_phys(cpu->ds, offset)] = cpu->r_ax.al;
        return 3;
    }

    case 0xF4: /* HLT */
        cpu->halted = 1;
        return 1;

    default:
        cpu->ip = start_ip;
        return -1;
    }
}

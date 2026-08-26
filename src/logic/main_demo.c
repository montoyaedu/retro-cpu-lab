/*
 * Demo/self-test del simulatore di porte. Non e' un framework di test, e' un
 * "prova e guarda cosa succede": lancialo, poi mettici breakpoint dentro con
 * gdb per vedere come si propaga un segnale bit a bit.
 */
#include <stdio.h>
#include "gates.h"

static void check(const char *label, int got, int want) {
    printf("%-28s got=%d want=%d  %s\n", label, got, want, got == want ? "OK" : "FAIL");
}

int main(void) {
    printf("=== porte base ===\n");
    check("NAND(0,0)", nand_gate(0, 0), 1);
    check("NAND(1,1)", nand_gate(1, 1), 0);
    check("NOT(0)",    not_gate(0), 1);
    check("AND(1,1)",  and_gate(1, 1), 1);
    check("OR(0,0)",   or_gate(0, 0), 0);
    check("XOR(1,0)",  xor_gate(1, 0), 1);
    check("XOR(1,1)",  xor_gate(1, 1), 0);

    printf("\n=== SR latch ===\n");
    sr_latch_t l;
    sr_latch_init(&l);
    sr_latch_step(&l, 1, 0); /* set */
    check("SR set -> q", l.q, 1);
    sr_latch_step(&l, 0, 1); /* reset */
    check("SR reset -> q", l.q, 0);

    printf("\n=== D latch (registro a 1 bit) ===\n");
    d_latch_t d;
    d_latch_init(&d);
    d_latch_step(&d, 1, 1); /* enable=1: q insegue d */
    check("D latch d=1,en=1 -> q", d.latch.q, 1);
    d_latch_step(&d, 0, 0); /* enable=0: q "congelato" */
    check("D latch d=0,en=0 -> q resta", d.latch.q, 1);

    printf("\n=== adder ===\n");
    full_adder_out_t f = full_adder(1, 1, 1); /* 1+1+1 = 11 in binario */
    check("full_adder(1,1,1).sum", f.sum, 1);
    check("full_adder(1,1,1).carry_out", f.carry_out, 1);

    adder8_out_t a8 = adder8(200, 100, 0); /* 200+100 = 300, trabocca su 8 bit */
    printf("adder8(200,100): sum=%u carry_out=%d (atteso: sum=44, carry=1)\n",
           a8.sum, a8.carry_out);

    return 0;
}

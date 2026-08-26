#include "gates.h"

bit_t nand_gate(bit_t a, bit_t b) {
    return !(a && b);
}

bit_t not_gate(bit_t a) {
    return nand_gate(a, a);
}

bit_t and_gate(bit_t a, bit_t b) {
    bit_t n = nand_gate(a, b);
    return not_gate(n);
}

bit_t or_gate(bit_t a, bit_t b) {
    bit_t na = not_gate(a);
    bit_t nb = not_gate(b);
    return nand_gate(na, nb); /* De Morgan: a OR b = NOT(NOT a AND NOT b) */
}

bit_t xor_gate(bit_t a, bit_t b) {
    bit_t n1 = nand_gate(a, b);
    bit_t n2 = nand_gate(a, n1);
    bit_t n3 = nand_gate(b, n1);
    return nand_gate(n2, n3); /* classica rete a 4 NAND per XOR */
}

void sr_latch_init(sr_latch_t *l) {
    l->q = 0;
    l->q_not = 1;
}

/* Latch SR con porte NAND: gli ingressi sono attivi bassi nel circuito reale
 * (NAND-based SR latch), ma qui esponiamo un'interfaccia attiva alta (s=1
 * pone, r=1 resetta) e facciamo noi la conversione, per restare intuitivi. */
void sr_latch_step(sr_latch_t *l, bit_t s, bit_t r) {
    bit_t s_n = not_gate(s);
    bit_t r_n = not_gate(r);

    /* risolviamo il feedback incrociato iterando due volte: e' un modo
     * semplice per simulare la stabilizzazione del circuito senza un vero
     * motore ad eventi. */
    bit_t q = l->q, q_not = l->q_not;
    for (int i = 0; i < 2; i++) {
        q = nand_gate(s_n, q_not);
        q_not = nand_gate(r_n, q);
    }
    l->q = q;
    l->q_not = q_not;
}

void d_latch_init(d_latch_t *l) {
    sr_latch_init(&l->latch);
}

void d_latch_step(d_latch_t *l, bit_t d, bit_t enable) {
    if (!enable) return; /* trasparente solo quando enable=1: "level-triggered" */
    bit_t s = and_gate(d, enable);
    bit_t r = and_gate(not_gate(d), enable);
    sr_latch_step(&l->latch, s, r);
}

half_adder_out_t half_adder(bit_t a, bit_t b) {
    half_adder_out_t out;
    out.sum = xor_gate(a, b);
    out.carry = and_gate(a, b);
    return out;
}

full_adder_out_t full_adder(bit_t a, bit_t b, bit_t carry_in) {
    half_adder_out_t h1 = half_adder(a, b);
    half_adder_out_t h2 = half_adder(h1.sum, carry_in);
    full_adder_out_t out;
    out.sum = h2.sum;
    out.carry_out = or_gate(h1.carry, h2.carry);
    return out;
}

adder8_out_t adder8(unsigned char a, unsigned char b, bit_t carry_in) {
    adder8_out_t out;
    out.sum = 0;
    bit_t carry = carry_in;
    for (int i = 0; i < 8; i++) {
        bit_t bit_a = (a >> i) & 1;
        bit_t bit_b = (b >> i) & 1;
        full_adder_out_t f = full_adder(bit_a, bit_b, carry);
        out.sum |= (unsigned char)(f.sum << i);
        carry = f.carry_out;
    }
    out.carry_out = carry;
    return out;
}

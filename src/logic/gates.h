/*
 * gates.h — simulatore minimale di porte logiche in C.
 *
 * Filosofia: come nei "digital trainer" (breadboard + porte TTL), si parte
 * da un'unica primitiva (NAND) e si costruisce tutto il resto per
 * composizione: NOT, AND, OR, XOR, poi un latch SR, un flip-flop D, un
 * registro a N bit, un half/full adder. Da qui si puo' arrivare a costruire
 * un ALU e infine una CPU giocattolo (vedi src/cpu-scratch/).
 *
 * Il "bit" e' rappresentato come int (0/1) per semplicita' didattica: non e'
 * pensato per essere veloce, ma per essere leggibile e ispezionabile passo
 * passo (anche sotto gdb, mettendo breakpoint in ogni funzione).
 */
#ifndef GATES_H
#define GATES_H

typedef int bit_t; /* vale sempre 0 o 1 */

/* --- primitiva ------------------------------------------------------------ */
bit_t nand_gate(bit_t a, bit_t b);

/* --- derivate da NAND ------------------------------------------------------ */
bit_t not_gate(bit_t a);
bit_t and_gate(bit_t a, bit_t b);
bit_t or_gate(bit_t a, bit_t b);
bit_t xor_gate(bit_t a, bit_t b);

/* --- memoria a 1 bit -------------------------------------------------------
 * Un latch SR e' il primo elemento con "stato": l'uscita dipende dalla
 * storia, non solo dagli ingressi correnti. E' la base di ogni registro.
 */
typedef struct {
    bit_t q;      /* stato corrente */
    bit_t q_not;  /* complemento, tenuto per coerenza col circuito reale */
} sr_latch_t;

void sr_latch_init(sr_latch_t *l);
void sr_latch_step(sr_latch_t *l, bit_t s, bit_t r);

/* Flip-flop D level-triggered: quando enable=1, q insegue d.
 * Componendo N flip-flop D con lo stesso enable si ottiene un registro. */
typedef struct {
    sr_latch_t latch;
} d_latch_t;

void d_latch_init(d_latch_t *l);
void d_latch_step(d_latch_t *l, bit_t d, bit_t enable);

/* --- aritmetica ------------------------------------------------------------ */
typedef struct { bit_t sum; bit_t carry; } half_adder_out_t;
half_adder_out_t half_adder(bit_t a, bit_t b);

typedef struct { bit_t sum; bit_t carry_out; } full_adder_out_t;
full_adder_out_t full_adder(bit_t a, bit_t b, bit_t carry_in);

/* Somma a 8 bit costruita concatenando 8 full adder (ripple-carry),
 * esattamente come nell'ALU di un 74181 o di un 6502 semplificato. */
typedef struct { unsigned char sum; bit_t carry_out; } adder8_out_t;
adder8_out_t adder8(unsigned char a, unsigned char b, bit_t carry_in);

#endif /* GATES_H */

/*
 * cpu.h — scheletro per un emulatore Intel 4004, il primo microprocessore
 * commerciale (1971). E' volutamente il piu' semplice della collezione, e
 * il piu' istruttivo su "cos'e' davvero un processore" senza le comodita'
 * di 6502/8086.
 *
 * Caratteristiche chiave da modellare:
 *  - bus dati a 4 bit (un nibble): registri, ALU, tutto lavora a 4 bit.
 *    Per rappresentare un numero decimale servono piu' nibble (BCD),
 *    esattamente come faceva la calcolatrice Busicom per cui fu progettato.
 *  - 16 registri general purpose (R0-R15) da 4 bit ciascuno, spesso usati
 *    in coppie da 8 bit per indirizzi.
 *  - program counter a 12 bit (4096 nibble di ROM indirizzabili: 4 KB).
 *  - bus indirizzi/dati multiplexato: indirizzi e dati condividono gli
 *    stessi pin fisici in momenti diversi (qui, in emulazione, questo non
 *    ha conseguenze dirette sul modello C, ma vale la pena saperlo: e'
 *    proprio quello che rende il 4004 "Von Neumann" in modo estremo).
 *  - niente stack hardware in RAM: uno stack di soli 3 livelli per le
 *    subroutine, implementato con registri dedicati (non in memoria!).
 *    Questo limita la profondita' di nesting delle chiamate a 3 — un
 *    vincolo che oggi sembra impensabile.
 *
 * Roadmap:
 *   1. Stato macchina qui sotto (fatto).
 *   2. Implementa un sottoinsieme minimo del set di istruzioni 4004
 *      (46 istruzioni in tutto): NOP, LDM (load immediate in accumulatore),
 *      ADD, SUB, alcune di salto (JUN, JCN).
 *   3. Scrivi un piccolo programma a mano (in nibble, non serve un
 *      assemblatore: puoi scrivere gli opcode direttamente come array C)
 *      che somma due numeri a 1 nibble e verifica il risultato.
 *   4. Confronta la scarsita' di risorse del 4004 con la ricchezza del
 *      6502 (10 anni dopo): e' un buon modo per "sentire" cosa ha comprato
 *      un decennio di progresso nella microelettronica.
 */
#ifndef CPU4004_H
#define CPU4004_H

#include <stdint.h>
#include <stddef.h>

#define ROM_SIZE 4096       /* 12 bit di program counter */
#define NUM_REGS 16          /* R0-R15, 4 bit ciascuno */
#define CALL_STACK_DEPTH 3   /* limite reale hardware, non arbitrario */

typedef struct {
    uint8_t  acc;      /* accumulatore, 4 bit (tenuto in un byte, alto a 0) */
    uint8_t  carry;    /* singolo bit di carry */
    uint8_t  regs[NUM_REGS]; /* ogni elemento vale 0..15 */

    uint16_t pc;       /* 12 bit effettivi */
    uint16_t call_stack[CALL_STACK_DEPTH];
    uint8_t  call_sp;  /* 0..3 */

    uint8_t rom[ROM_SIZE]; /* qui teniamo un nibble per byte, per semplicita'
                             * di indicizzazione: spreca meta' della memoria
                             * host ma rende il codice leggibile */
} cpu4004_t;

void cpu4004_reset(cpu4004_t *cpu);
void cpu4004_load(cpu4004_t *cpu, uint16_t addr, const uint8_t *nibbles, size_t len);

/* Da implementare. */
int cpu4004_step(cpu4004_t *cpu);

#endif /* CPU4004_H */

/*
 * toycpu.h — una CPU giocattolo costruita sopra le porte logiche di
 * src/logic/ (usa adder8() per la ALU), con architettura Harvard
 * deliberata: memoria programma e memoria dati sono due array C separati,
 * a differenza del 6502 (Von Neumann puro, un solo array `mem`). Vedi
 * docs/von-neumann-vs-harvard.md per l'esperimento che confronta i due.
 *
 * Set di istruzioni minimo, un byte opcode + un byte operando ciascuna:
 *   LOAD_IMM  n      acc = n
 *   LOAD_MEM  addr   acc = data[addr]
 *   STORE     addr   data[addr] = acc
 *   ADD_IMM   n      acc = acc + n   (via adder8: e' hardware "vero", non +)
 *   ADD_MEM   addr   acc = acc + data[addr]
 *   JMP       addr   pc = addr
 *   JZ        addr   if (acc == 0) pc = addr
 *   HALT             ferma l'esecuzione
 *
 * E' deliberatamente piu' semplice del 6502 (un solo registro, l'accumulatore)
 * per tenere il focus sulla domanda "come si costruisce una CPU da porte
 * logiche", non su quante istruzioni ha un set reale.
 */
#ifndef TOYCPU_H
#define TOYCPU_H

#include <stdint.h>
#include <stddef.h>

#define PROG_SIZE 256
#define DATA_SIZE 256

typedef enum {
    OP_LOAD_IMM = 0x01,
    OP_LOAD_MEM = 0x02,
    OP_STORE    = 0x03,
    OP_ADD_IMM  = 0x04,
    OP_ADD_MEM  = 0x05,
    OP_JMP      = 0x06,
    OP_JZ       = 0x07,
    OP_HALT     = 0xFF,
} opcode_t;

typedef struct {
    uint8_t acc;
    uint8_t pc;
    int halted;

    /* Harvard: due spazi di memoria separati, niente in comune. Scrivere in
     * `data` non puo' mai raggiungere `program`: non e' una policy imposta
     * dal codice, e' impossibile per costruzione, esattamente come in un
     * vero microcontrollore Harvard. */
    uint8_t program[PROG_SIZE][2]; /* [opcode, operando] per ogni "riga" */
    uint8_t data[DATA_SIZE];
} toycpu_t;

void toycpu_reset(toycpu_t *cpu);
void toycpu_load_program(toycpu_t *cpu, const uint8_t (*instrs)[2], size_t count);
void toycpu_run(toycpu_t *cpu, int max_steps);

#endif /* TOYCPU_H */

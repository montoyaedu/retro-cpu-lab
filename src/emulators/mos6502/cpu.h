/*
 * cpu.h — scheletro di un emulatore 6502.
 *
 * Non e' un emulatore completo: e' la struttura minima (stato + memoria +
 * un ciclo fetch/decode/execute con una manciata di opcode reali) da cui
 * partire per implementare via via il resto del set di istruzioni. La lista
 * degli opcode 6502 e' ben documentata (150 istruzioni "logiche", ~56 mnemonici
 * x molte modalita' di indirizzamento = 256 valori di opcode, non tutti usati):
 * implementarli uno alla volta, con un test per ciascuno, e' l'esercizio.
 */
#ifndef CPU6502_H
#define CPU6502_H

#include <stdint.h>
#include <stddef.h>

#define MEM_SIZE 0x10000 /* 64 KB: tutto lo spazio di indirizzamento, Von Neumann */

typedef struct {
    uint8_t  a, x, y;   /* registri a 8 bit */
    uint8_t  sp;        /* stack pointer, sempre in pagina 1: 0x0100 + sp */
    uint16_t pc;        /* program counter, 16 bit */

    /* status register, esposto sia come byte che come singoli flag per
     * comodita' di debug (occhio a tenerli sincronizzati se li usi cosi'). */
    union {
        uint8_t byte;
        struct {
            uint8_t c : 1; /* carry */
            uint8_t z : 1; /* zero */
            uint8_t i : 1; /* interrupt disable */
            uint8_t d : 1; /* decimal mode (non implementato qui: raro nei giochi) */
            uint8_t b : 1; /* break */
            uint8_t unused : 1;
            uint8_t v : 1; /* overflow */
            uint8_t n : 1; /* negative */
        } flags;
    } p;

    uint8_t mem[MEM_SIZE];
} cpu6502_t;

void cpu6502_reset(cpu6502_t *cpu);

/* Esegue una singola istruzione a partire da cpu->pc, aggiornando pc, i
 * registri e i flag. Ritorna il numero di cicli di clock consumati (utile
 * in futuro per sincronizzare con video/audio, come fanno gli emulatori
 * veri per l'Atari). */
int cpu6502_step(cpu6502_t *cpu);

/* Carica `len` byte in memoria a partire da `addr` (utile per iniettare un
 * piccolo programma di test senza dover passare da un vero assemblatore). */
void cpu6502_load(cpu6502_t *cpu, uint16_t addr, const uint8_t *data, size_t len);

#endif /* CPU6502_H */

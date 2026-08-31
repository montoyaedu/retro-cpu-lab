/*
 * cpu.h — stato e interfaccia del primo sottoinsieme 8086/8088 eseguibile.
 *
 * L'8086 e' molto piu' complesso del 6502: registri a 16 bit con alias a 8
 * bit (AX = AH:AL), segmentazione (CS:IP, DS, ES, SS), un set di istruzioni
 * con codifica a lunghezza variabile (1-6 byte, con prefissi, ModRM e
 * displacement; il SIB arrivera' solo con il 386). Non tentare di
 * implementarlo tutto in un colpo solo: il decoder qui presente nasce dal
 * programma minimo in `labs/asm-compare/01-repeated-addition/`.
 *
 * Roadmap suggerita:
 *   1. Registri + memoria (1 MB indirizzabile: 20 bit via segmento:offset,
 *      indirizzo fisico = segmento*16 + offset — e' la parte concettualmente
 *      piu' "aliena" rispetto al 6502: stesso indirizzo fisico raggiungibile
 *      da piu' coppie segmento:offset diverse).
 *   2. Estendere il decoder: MOV reg,imm16 (0xB8-0xBF), MOV reg,reg (0x89/0x8B
 *      con ModRM), ADD/SUB/CMP reg,reg, JMP rel8 (0xEB), Jcc rel8, INT
 *      (giusto abbastanza per intercettare INT 0x10 e stampare a console
 *      invece di emulare davvero un adattatore video).
 *   3. Una "BIOS finta": invece di emulare l'hardware video reale, intercetta
 *      INT 0x10 AH=0x0E e stampa il carattere su stdout. E' cosi' che molti
 *      emulatori didattici bootstrap-pano l'I/O senza dover scrivere un
 *      emulatore VGA completo.
 *   4. Una volta che `hello.asm` gira, prova un programma un po' piu'
 *      complesso (un ciclo con contatore, una subroutine con CALL/RET) e
 *      aggiungi gli opcode che mancano via via.
 *
 * Nota sulla codifica ModRM: e' la parte piu' delicata da implementare bene.
 * Vale la pena leggere una guida dedicata (es. l'Intel 8086 Family User's
 * Manual originale, oppure la sezione ModRM di un qualsiasi manuale x86
 * moderno: la logica base non e' cambiata da 47 anni) prima di scrivere il
 * decoder.
 */
#ifndef CPU8086_H
#define CPU8086_H

#include <stdint.h>
#include <stddef.h>

#define MEM_SIZE (1 << 20) /* 1 MB: tutto lo spazio indirizzabile dall'8086 */

typedef struct {
    /* registri general purpose, esposti sia a 16 bit che con gli alias a 8
     * bit alto/basso, esattamente come sull'hardware vero (AX = AH:AL). */
    union { uint16_t ax; struct { uint8_t al, ah; }; } r_ax;
    union { uint16_t bx; struct { uint8_t bl, bh; }; } r_bx;
    union { uint16_t cx; struct { uint8_t cl, ch; }; } r_cx;
    union { uint16_t dx; struct { uint8_t dl, dh; }; } r_dx;

    uint16_t si, di, bp, sp;

    uint16_t cs, ds, es, ss; /* registri di segmento */
    uint16_t ip;             /* instruction pointer, relativo a CS */

    uint16_t flags; /* CF, ZF, SF, OF, ... impacchettati come sull'hardware */

    int halted;

    uint8_t mem[MEM_SIZE];
} cpu8086_t;

enum {
    CPU8086_CF = 0x0001,
    CPU8086_PF = 0x0004,
    CPU8086_AF = 0x0010,
    CPU8086_ZF = 0x0040,
    CPU8086_SF = 0x0080,
    CPU8086_OF = 0x0800,
};

void cpu8086_reset(cpu8086_t *cpu);
void cpu8086_load(cpu8086_t *cpu, uint32_t phys_addr, const uint8_t *data, size_t len);

/* indirizzo fisico = segmento*16 + offset (troncato a 20 bit sull'8086 reale) */
static inline uint32_t seg_to_phys(uint16_t segment, uint16_t offset) {
    return (uint32_t)(((uint32_t)segment << 4) + offset) & 0xFFFFF;
}

/* Fetch/decode/execute del sottoinsieme documentato nel README.
 * Ritorna il numero di byte dell'istruzione, o -1 se l'opcode non e' gestito. */
int cpu8086_step(cpu8086_t *cpu);

#endif /* CPU8086_H */

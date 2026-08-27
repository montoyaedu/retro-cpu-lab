/*
 * sap1.h — CPU SAP-1, STEP 0.
 *
 * Vedi docs/sap1.md per il percorso completo. Questo file e' deliberatamente
 * il minimo che "sembra" una CPU e non lo e' ancora del tutto:
 *
 *   - solo due registri: PC e ACC, entrambi 4 bit.
 *   - fetch "magico": sap1.c legge mem[pc] in un colpo solo e spacchetta i
 *     due nibble. NON c'e' MAR, NON c'e' IR. Questa bugia viene smontata in
 *     step1, dove il fetch diventa una sequenza di trasferimenti su bus.
 *   - Von Neumann: un solo array mem[16]. Codice e dati nello stesso spazio.
 *
 * Parola istruzione: 8 bit = [ opcode:4 | operando:4 ].
 *   0xA3  ->  opcode 0xA (ADD), operando 0x3  ->  "ADD dalla cella 3"
 *
 * Istruzioni che FUNZIONANO a step0: NOP, LDA, OUT, HLT.
 * ADD e' nella tabella ma non e' implementabile senza il registro B: la
 * switch la intercetta e ferma la macchina con un fault esplicativo.
 */
#ifndef SAP1_H
#define SAP1_H

#include <stdint.h>
#include <stddef.h>

#define SAP1_MEM_SIZE 16   /* 4 bit di indirizzo */

/* Nibble alto della parola istruzione. Vedi docs/sap1.md per il perche' di
 * questi valori (ADD=1010 / SUB=1011 differiscono nel bit 0 = "sottrai"). */
typedef enum {
    SAP1_NOP = 0x0,
    SAP1_LDA = 0x1,
    SAP1_STA = 0x4,
    SAP1_ADD = 0xA,
    SAP1_SUB = 0xB,
    SAP1_JMP = 0xC,
    SAP1_JZ  = 0xD,
    SAP1_OUT = 0xE,
    SAP1_HLT = 0xF,
} sap1_op_t;

/* Compone una parola istruzione dai due nibble. */
#define SAP1_WORD(op, operand) ((uint8_t)(((op) << 4) | ((operand) & 0x0F)))

typedef struct {
    uint8_t pc;    /* 4 bit effettivi (0..15) */
    uint8_t acc;   /* 4 bit effettivi (0..15) */
    uint8_t out;   /* registro di uscita, cosi' c'e' qualcosa da guardare */

    int halted;
    const char *fault; /* NULL se tutto ok; altrimenti spiega perche' ci si e' fermati */

    uint8_t mem[SAP1_MEM_SIZE];
} sap1_t;

void sap1_reset(sap1_t *cpu);
void sap1_load(sap1_t *cpu, const uint8_t *words, size_t count);

/* Esegue fino a HLT, a un fault, o a max_steps istruzioni.
 * Se trace != 0 stampa una riga per istruzione (pc, mnemonico, acc, out). */
void sap1_run(sap1_t *cpu, int max_steps, int trace);

const char *sap1_mnemonic(sap1_op_t op);

#endif /* SAP1_H */

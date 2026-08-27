/*
 * main_demo.c — SAP-1 STEP 0.
 *
 * Programma minimo: carica un valore dalla memoria, lo manda in uscita
 * (questo funziona), poi prova a sommargli un altro valore (questo NO).
 *
 * Pseudocodice:
 *   ACC = mem[14]     ; = 3
 *   OUT               ; stampa 3   <- prova che la macchina gira
 *   ACC = ACC + mem[15]   ; <- il muro: serve il registro B (step2)
 *   OUT
 *   HLT
 *
 * Layout memoria (Von Neumann: codice e dati insieme in mem[16]):
 *   0..4  = codice
 *   14    = 3   (primo addendo)
 *   15    = 4   (secondo addendo)
 */
#include <stdio.h>
#include "sap1.h"

int main(void) {
    sap1_t cpu;
    sap1_reset(&cpu);

    const uint8_t prog[SAP1_MEM_SIZE] = {
        [0]  = SAP1_WORD(SAP1_LDA, 14),
        [1]  = SAP1_WORD(SAP1_OUT, 0),
        [2]  = SAP1_WORD(SAP1_ADD, 15),   /* qui si ferma */
        [3]  = SAP1_WORD(SAP1_OUT, 0),
        [4]  = SAP1_WORD(SAP1_HLT, 0),
        [14] = 3,
        [15] = 4,
    };

    sap1_load(&cpu, prog, SAP1_MEM_SIZE);

    printf("SAP-1 step0 — registri: PC e ACC (4 bit). Fetch magico, niente MAR/IR.\n\n");
    sap1_run(&cpu, 100, /*trace=*/1);
    printf("\n");

    if (cpu.fault) {
        printf("FAULT @pc=%u: %s\n", cpu.pc, cpu.fault);
        printf("\nEra il punto. Quando questo messaggio ti sembra ovvio, apri step1.\n");
        return 0;   /* il fault e' il risultato atteso di step0 */
    }

    printf("out finale = %u, halted = %d\n", cpu.out, cpu.halted);
    return 0;
}

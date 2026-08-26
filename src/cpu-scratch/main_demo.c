/*
 * main_demo.c — programma per la CPU giocattolo: somma i numeri da 1 a 5
 * (risultato atteso: 15) usando solo LOAD/ADD/STORE/JZ/JMP, per esercitare
 * un ciclo vero con condizione di uscita, non solo istruzioni lineari.
 *
 * Pseudocodice equivalente:
 *   data[0] = 0         ; totale
 *   data[1] = 5         ; contatore, conta alla rovescia
 *   loop:
 *     if data[1] == 0: goto end
 *     data[0] = data[0] + data[1]
 *     data[1] = data[1] - 1
 *     goto loop
 *   end:
 *     halt
 */
#include <stdio.h>
#include "toycpu.h"

int main(void) {
    toycpu_t cpu;
    toycpu_reset(&cpu);

    /* indirizzi dati: 0 = totale, 1 = contatore */
    const uint8_t prog[][2] = {
        /* 0  */ {OP_LOAD_IMM, 0},
        /* 1  */ {OP_STORE, 0},       /* data[0] = 0 (totale)     */
        /* 2  */ {OP_LOAD_IMM, 5},
        /* 3  */ {OP_STORE, 1},       /* data[1] = 5 (contatore)  */
        /* 4  */ {OP_LOAD_MEM, 1},    /* loop: acc = data[1]      */
        /* 5  */ {OP_JZ, 13},         /* if acc==0 goto end (13)  */
        /* 6  */ {OP_LOAD_MEM, 0},
        /* 7  */ {OP_ADD_MEM, 1},
        /* 8  */ {OP_STORE, 0},       /* data[0] += data[1]       */
        /* 9  */ {OP_LOAD_MEM, 1},
        /* 10 */ {OP_ADD_IMM, 255},   /* acc = data[1] - 1 (255 = -1 mod 256) */
        /* 11 */ {OP_STORE, 1},       /* data[1]--                */
        /* 12 */ {OP_JMP, 4},         /* torna al loop            */
        /* 13 */ {OP_HALT, 0},        /* end                      */
    };

    toycpu_load_program(&cpu, prog, sizeof(prog) / sizeof(prog[0]));
    toycpu_run(&cpu, 1000);

    printf("totale (data[0]) = %d (atteso 15)\n", cpu.data[0]);
    printf("pc finale = %d, halted = %d\n", cpu.pc, cpu.halted);

    return cpu.data[0] == 15 ? 0 : 1;
}

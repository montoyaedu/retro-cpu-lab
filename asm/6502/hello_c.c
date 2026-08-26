/*
 * hello_c.c — stesso "hello world", ma scritto in C e compilato con cc65 per
 * target Atari. Serve da controprova: se hello.s (asm puro) da' problemi di
 * linking sulla tua versione di cc65, questo compila quasi sempre, e ti da'
 * comunque assembly generato da ispezionare con:
 *
 *   cl65 -t atari -S hello_c.c -o hello_c.s   # genera solo l'asm, non linka
 *
 * E' anche l'esercizio gemello di c-to-asm/: stessa domanda ("cosa genera
 * il compilatore?"), ma questa volta il bersaglio e' un 6502 a 8 bit invece
 * di un x86-64 — le differenze (niente stack frame implicito comodo, uso
 * pesante di zero page invece di registri, niente moltiplicazione hardware)
 * saltano subito all'occhio.
 */
#include <stdio.h>

int main(void) {
    printf("Ciao dall'Atari 800XL, stavolta compilato da C.\n");
    return 0;
}

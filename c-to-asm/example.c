/*
 * example.c — piccolo banco di prova per guardare cosa genera il compilatore.
 *
 * Uso tipico (dentro il container):
 *   gcc -S -O0 -fverbose-asm example.c -o example.O0.s
 *   gcc -S -O2 -fverbose-asm example.c -o example.O2.s
 *   diff example.O0.s example.O2.s   # per vedere cosa cambia l'ottimizzatore
 *
 * Ogni funzione qui sotto illumina un aspetto diverso della traduzione
 * C -> assembly x86-64 (System V ABI, quella usata da gcc su Linux):
 *
 *  - add: funzione pura a due argomenti -> vedi come i primi due interi
 *    arrivano in %edi/%esi (registri, non stack: e' la ABI dei chiamanti),
 *    e il prologue/epilogue (push %rbp; mov %rsp,%rbp ... leave; ret) a -O0,
 *    che sparisce quasi del tutto a -O2 (frame pointer omission).
 *
 *  - sum_loop: un ciclo for. A -O0 resta un ciclo letterale con salti;
 *    a -O2 aspettati unrolling e/o istruzioni vettoriali (SSE) se gcc decide
 *    che conviene.
 *
 *  - call_twice: chiama add() due volte. A -O0 vedi due `call add` reali;
 *    a -O2 molto probabilmente add() viene inlineata (nessuna `call`).
 *
 *  - struct Point + make_point/dot: come vengono passate struct piccole
 *    (spesso in registri, "packed" in un solo registro a 64 bit) contro
 *    struct grandi (passate per indirizzo nascosto, "sret").
 */

int add(int a, int b) {
    return a + b;
}

int sum_loop(int n) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        total += i;
    }
    return total;
}

int call_twice(int a, int b) {
    return add(a, b) + add(b, a);
}

typedef struct {
    int x;
    int y;
} Point;

Point make_point(int x, int y) {
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

int dot(Point a, Point b) {
    return a.x * b.x + a.y * b.y;
}

# Emulatore 8086/8088 — stato: solo scheletro

`cpu.h` contiene lo stato macchina (registri, segmenti, memoria da 1 MB) e la
roadmap commentata. Manca ancora `cpu.c` con il decoder: e' il prossimo
esercizio.

Perche' l'8086/8088 e non un altro x86: e' il processore dell'IBM PC
originale e (8088, bus dati a 8 bit invece di 16) del primo IBM PC 5150 — il
punto di origine di tutta la famiglia x86 che gira ancora oggi nel tuo
laptop/nel container. Capire com'era fatto "alla radice" (segmentazione,
niente protezione di memoria, niente modalita' protetta) aiuta a capire
*perche'* x86-64 e' fatto com'e' oggi (e quanta storia si porta dietro).

Punto di partenza consigliato: implementa solo gli opcode che servono a far
girare `asm/x86/hello.asm` (vedi la roadmap in `cpu.h`), poi estendi.

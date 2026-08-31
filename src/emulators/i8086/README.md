# Emulatore 8086/8088 — primo sottoinsieme eseguibile

Il decoder esegue per ora soltanto gli opcode necessari al primo laboratorio
comparativo con il 6502:

- `MOV AL, imm8`
- `MOV CX, imm16`
- `ADD AL, imm8`
- `DEC CX`
- `JNZ rel8`
- `MOV moffs8, AL`
- `HLT`

Esegui il test con `make run`. L'obiettivo non e' coprire subito l'intero 8086,
ma aggiungere istruzioni quando un programma reale ne manifesta la necessita'.

Perche' l'8086/8088 e non un altro x86: e' il processore dell'IBM PC
originale e (8088, bus dati a 8 bit invece di 16) del primo IBM PC 5150 — il
punto di origine di tutta la famiglia x86 che gira ancora oggi nel tuo
laptop/nel container. Capire com'era fatto "alla radice" (segmentazione,
niente protezione di memoria, niente modalita' protetta) aiuta a capire
*perche'* x86-64 e' fatto com'e' oggi (e quanta storia si porta dietro).

Punto di partenza consigliato: implementa solo gli opcode che servono a far
girare `asm/x86/hello.asm` (vedi la roadmap in `cpu.h`), poi estendi.

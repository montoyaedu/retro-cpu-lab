; Calcola 3 * 4 mediante somme ripetute.
; Risultato: AL = 0Ch e memoria DS:0010h = 0Ch.

BITS 16
ORG 0

start:
        mov al, 0
        mov cx, 4

loop:
        add al, 3
        dec cx
        jnz loop

        mov [0x0010], al
        hlt

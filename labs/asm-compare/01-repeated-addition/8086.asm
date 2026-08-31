; Calcola 3 * 4 mediante somme ripetute.
; Risultato: AL = 0Ch e memoria DS:0010h = 0Ch.
;
; Sintassi NASM/Intel: quasi sempre `istruzione destinazione, sorgente`.
; Commenti, direttive, label, virgole e parentesi quadre non sono byte della
; CPU. Vedi reading-the-code.md per separare sintassi, ISA e microarchitettura.

BITS 16                        ; direttiva NASM: genera istruzioni a 16 bit
ORG 0                          ; direttiva NASM: il primo byte avra' offset 0000

start:                         ; label: nome umano per CS:0000
        mov al, 0              ; MOVe/copia 0 in Accumulator Low (8 bit)
                                ; B0 = 10110000; 00 e' il dato immediato
        mov cx, 4              ; MOVe/copia 4 nel Count register (16 bit)
                                ; B9 = 10111001; 04 00 e' 0004 little-endian

loop:                          ; label: l'assembler la risolvera' come offset 0005
        add al, 3              ; ADD: AL <- AL + 3, senza il vecchio carry
                                ; 04 = 00000100; 03 e' il dato immediato
        dec cx                 ; DECrement Count register: CX <- CX - 1
                                ; 49 = 01001001; aggiorna ZF ma preserva CF
        jnz loop               ; Jump if Not Zero: salta quando ZF = 0
                                ; 75 = 01110101; FB = -5 porta da 000A a 0005

        mov [0x0010], al       ; [] = memoria; copia AL in DS:0010
                                ; A2 = 10100010; 10 00 e' l'offset little-endian
        hlt                    ; HaLT: F4 = 11110100, arresta la CPU

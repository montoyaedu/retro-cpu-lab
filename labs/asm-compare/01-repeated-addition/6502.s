; Calcola 3 * 4 mediante somme ripetute.
; Risultato: A = $0C e memoria[$10] = $0C.

        .setcpu "6502"
        .segment "CODE"

start:
        lda #$00
        ldx #$04

loop:
        clc
        adc #$03
        dex
        bne loop

        sta $10
        brk

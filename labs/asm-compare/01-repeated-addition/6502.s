; Calcola 3 * 4 mediante somme ripetute.
; Risultato: A = $0C e memoria[$10] = $0C.
;
; Quanto sta dopo `;` e' un commento: l'assembler non lo mette nel binario.
; Le direttive e le label sono anch'esse metadati per l'assembler. Soltanto
; opcode e operandi diventano byte. Vedi reading-the-code.md per la lettura
; completa della sintassi, dei registri e dei compromessi hardware.

        .setcpu "6502"         ; direttiva ca65: accetta il set di opcode 6502
        .segment "CODE"        ; direttiva del linker: colloca qui il codice

start:                         ; label: nome umano per l'indirizzo $0600
        lda #$00               ; LoaD Accumulator, immediato
                                ; # = usa il valore, $ = esadecimale
                                ; A9 = 10101001; il byte successivo 00 e' il dato
        ldx #$04               ; LoaD X register, immediato
                                ; A2 = 10100010; X e' il registro indice/contatore

loop:                          ; label: l'assembler la risolvera' come $0604
        clc                    ; CLear Carry: C <- 0
                                ; 18 = 00011000; ADC leggerebbe il vecchio carry
        adc #$03               ; ADd with Carry: A <- A + 3 + C
                                ; 69 = 01101001; 03 e' l'operando immediato
        dex                    ; DEcrement X: X <- X - 1
                                ; CA = 11001010; aggiorna i flag Z e N
        bne loop               ; Branch if Not Equal, cioe' salta se Z = 0
                                ; D0 = 11010000; FA = -6 porta da $060A a $0604

        sta $10                ; STore Accumulator nella zero page
                                ; 85 = 10000101; 10 e' un indirizzo, non il dato 16
        brk                    ; BReaK: 00 = 00000000
                                ; qui il simulatore lo intercetta come stop;
                                ; sul 6502 reale entra nella sequenza di interrupt

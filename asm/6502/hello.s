; hello.s — assembly 6502, sintassi ca65, target Atari 8-bit (800XL incluso).
;
; Build (dentro il container, usa la toolchain cc65):
;   cl65 -t atari -o hello.xex hello.s
; Run nell'emulatore atari800:
;   atari800 -nobasic hello.xex
; (vedi anche `make asm-6502-hello` / `make atari-run` nella root)
;
; Il 6502 e' l'architettura giusta per iniziare con l'assembly "vero": solo
; 3 registri a 8 bit (A, X, Y), pochissime modalita' di indirizzamento,
; nessuna pipeline da capire. E' lo stesso processore di Atari 8-bit,
; Commodore 64, Apple II, NES (con variante 2A03).

        .export _main
        .import _cputc   ; da conio.h: stampa un carattere, arg in A (fastcall)

CIOV    = $E456               ; entry point CIO del sistema operativo Atari

_main:
        lda #<msg
        ldx #>msg
        jsr print_string
; Non basta un rts qui: il crt0 di cc65 per target atari, quando _main
; ritorna, lo richiama di nuovo (non ha un vero "sistema operativo" a cui
; tornare, essendo un .xex caricato direttamente) — risultato: lo schermo
; si riempie stampando il messaggio all'infinito. Un ciclo infinito esplicito
; e' il modo corretto di "finire" un programma bare-metal su questa
; piattaforma.
forever:
        jmp forever

; Stampa una stringa zero-terminated puntata da A/X (byte basso/alto),
; usando cputc() di cc65 char per char: didatticamente piu' chiaro che
; chiamare CIO direttamente, anche se meno "a metallo nudo".
print_string:
        sta ptr
        stx ptr+1
        ldy #0
@loop:
        lda (ptr),y
        beq @done
        jsr _cputc
        iny
        bne @loop
@done:
        rts

; ptr deve stare in zero page: e' un requisito hardware dell'indirizzamento
; indiretto indicizzato "(zp),y" del 6502, non una scelta stilistica — e'
; l'unica modalita' di indirizzamento che lo consente, ed esiste solo per
; indirizzi a 8 bit (0x00-0xFF).
.zeropage
ptr:    .res 2

.rodata
msg:    .byte "Ciao dall'Atari 800XL: 6502 a 8 bit, tre registri, nessuna pipeline.", 0

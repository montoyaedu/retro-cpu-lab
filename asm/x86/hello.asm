; hello.asm — assembly x86 in modalita' reale a 16 bit, lo stesso modello di
; programmazione dell'8086/8088 originale (registri a 16 bit, segmentazione,
; interrupt del BIOS). Non e' un eseguibile ELF: e' codice grezzo che parte
; dall'indirizzo 0x7C00, come farebbe un boot sector — vedi osdev/x86-toy-os
; per la versione bootabile via qemu.
;
; Assembla con:
;   nasm -f bin hello.asm -o hello.bin
;   xxd hello.bin   # per vedere i byte macchina prodotti

BITS 16
ORG 0x7C00

start:
    mov si, msg
.print_char:
    lodsb                ; carica byte da [SI] in AL, incrementa SI
    or al, al            ; AL == 0 ?
    jz .halt
    mov ah, 0x0E          ; funzione BIOS "teletype output"
    int 0x10              ; INT 10h/AH=0Eh: stampa il carattere in AL
    jmp .print_char
.halt:
    cli
    hlt

msg db "Ciao dal 1978: assembly x86 in modalita' reale.", 0

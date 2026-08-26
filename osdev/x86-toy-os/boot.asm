; boot.asm — bootloader minimo, primo mattone di un "toy OS".
;
; Un BIOS carica il primo settore (512 byte) di un disco all'indirizzo
; 0x7C00 e ci salta, se gli ultimi due byte sono la firma 0x55 0xAA. Questo
; e' letteralmente tutto quello che serve per far partire un sistema
; operativo: da qui in poi il codice ha il controllo completo della macchina
; (nessun OS sotto di lui).
;
; Build + run (vedi anche `make boot-hello` / `make osdev-run` nella root):
;   nasm -f bin boot.asm -o boot.img
;   qemu-system-i386 -drive format=raw,file=boot.img
;
; Roadmap naturale da qui (vedi anche docs/roadmap.md):
;   1. stampare una stringa (fatto sotto)
;   2. leggere altri settori dal disco (INT 13h) per caricare uno
;      "stage 2" piu' grande (il boot sector ha solo 512 byte, meno la
;      firma: pochissimo spazio per fare qualcosa di serio)
;   3. passare da 16-bit real mode a 32-bit protected mode (GDT, cr0)
;   4. impostare una IDT minimale per gestire interrupt/eccezioni
;   5. saltare in C (con un piccolo runtime, niente libc) per scrivere il
;      "kernel" vero e proprio in C invece che in asm puro

BITS 16
ORG 0x7C00

start:
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00        ; stack subito sotto il codice, cresce verso il basso

    mov si, msg
.print_char:
    lodsb
    or al, al
    jz .hang
    mov ah, 0x0E
    int 0x10
    jmp .print_char

.hang:
    cli
    hlt
    jmp .hang             ; nel caso un NMI svegli la CPU dall'HLT

msg db "toy-os stage0: bootloader vivo. Prossimo passo: stage2 via INT 13h.", \
       13, 10, 0

; --- padding + firma di boot obbligatoria -----------------------------------
times 510 - ($ - $$) db 0
dw 0xAA55

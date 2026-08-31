# Laboratorio 01 — lo stesso programma su 6502 e 8086

Il programma calcola `3 × 4` mediante somme ripetute, salva `12` all'indirizzo
`0x0010` e ferma la CPU. Non usa servizi BIOS o sistema operativo: gli stessi
byte prodotti dagli assembler vengono caricati direttamente nei due simulatori
C del repository.

Prima dell'esecuzione completa `worksheet.md` su carta.
Apri `solution.md` soltanto dopo aver calcolato indirizzi e byte: contiene la
tabella di confronto completa e la derivazione dei due salti relativi.
`reading-the-code.md` e' invece il commentario: spiega mnemonici, punteggiatura,
nomi dei registri, opcode binari e quanto ciascuna scelta favorisca davvero
l'elettronica sottostante.

## Esecuzione in Docker

Dalla root:

```sh
make compare-asm-01
```

Il target:

1. assembla `6502.s` con `ca65`/`ld65`;
2. assembla `8086.asm` con NASM;
3. verifica i byte macchina attesi;
4. carica i binari nei simulatori;
5. stampa una traccia istruzione per istruzione;
6. verifica che entrambe le CPU scrivano `0x0C` in memoria.

## Cosa confrontare

| Aspetto | 6502 | 8086 |
|---|---|---|
| risultato | accumulatore `A` | byte basso `AL` di `AX` |
| contatore | `X`, 8 bit | `CX`, 16 bit |
| carry prima della somma | `CLC` esplicito | `ADD` non include il carry precedente |
| decremento | `DEX` | `DEC CX` |
| condizione del ciclo | `BNE` legge `Z` | `JNZ` legge `ZF` |
| destinazione memoria | zero page `$10` | offset `DS:0010h` |
| fine didattica | `BRK` intercettato dal simulatore | `HLT` |

`BRK` su un 6502 reale non e' un semplice halt: avvia la sequenza di interrupt.
Il simulatore lo intercetta intenzionalmente come terminazione del laboratorio.

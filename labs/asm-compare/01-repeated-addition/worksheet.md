# Scheda su carta 01 — somme ripetute

Non aprire ancora `6502.s` e `8086.asm`. Parti dal comportamento:

```text
result = 0
counter = 4
while counter != 0:
    result = result + 3
    counter = counter - 1
memory[0x10] = result
stop
```

## Prima del simulatore

1. Scrivi una versione 6502 usando `A` come risultato e `X` come contatore.
2. Scrivi una versione 8086 usando `AL` come risultato e `CX` come contatore.
3. Indica quali istruzioni modificano il flag zero.
4. Calcola a mano lo spostamento relativo dei due salti.
5. Codifica ogni istruzione in binario ed esadecimale consultando soltanto le
   tabelle opcode originali.

## Tabella 6502

| Passo | PC | byte | istruzione | A prima | X prima | Z dopo | prossimo PC |
|---:|---:|---:|---|---:|---:|---:|---:|
| | | | | | | | |

## Tabella 8086

| Passo | CS:IP | byte | istruzione | AL prima | CX prima | ZF dopo | prossimo IP |
|---:|---:|---:|---|---:|---:|---:|---:|
| | | | | | | | |

Quando le due tracce sono complete, confrontale con `make compare-asm-01`.
Ogni divergenza va spiegata prima di correggere il foglio.

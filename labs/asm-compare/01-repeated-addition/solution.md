# Soluzione 01 — istruzioni, indirizzi e byte

Apri questa pagina soltanto dopo aver completato `worksheet.md`.

## 6502

Il programma viene caricato a `$0600`.

| indirizzo | byte | assembly | effetto essenziale |
|---:|---|---|---|
| `$0600` | `A9 00` | `LDA #$00` | `A <- 0`; aggiorna `Z`, `N` |
| `$0602` | `A2 04` | `LDX #$04` | `X <- 4`; aggiorna `Z`, `N` |
| `$0604` | `18` | `CLC` | `C <- 0` prima di `ADC` |
| `$0605` | `69 03` | `ADC #$03` | `A <- A + 3 + C` |
| `$0607` | `CA` | `DEX` | `X <- X - 1`; aggiorna `Z`, `N` |
| `$0608` | `D0 FA` | `BNE $0604` | salta se `Z=0` |
| `$060A` | `85 10` | `STA $10` | memoria zero page `$10 <- A` |
| `$060C` | `00` | `BRK` | stop convenzionale del simulatore |

Il displacement di `BNE` e' relativo all'indirizzo dell'istruzione seguente:

\[
\$0604-\$060A=-6=\$FA \quad\text{in complemento a due su 8 bit}
\]

Byte completi, 13 in tutto:

```text
A9 00 A2 04 18 69 03 CA D0 FA 85 10 00
```

## 8086

Il programma parte da `CS:IP = 0000:0000`; anche `DS` vale zero.

| indirizzo | byte | assembly | effetto essenziale |
|---:|---|---|---|
| `0000` | `B0 00` | `MOV AL,0` | `AL <- 0`; non modifica i flag |
| `0002` | `B9 04 00` | `MOV CX,4` | `CX <- 0004`; immediato little-endian |
| `0005` | `04 03` | `ADD AL,3` | `AL <- AL + 3`; aggiorna i flag |
| `0007` | `49` | `DEC CX` | `CX <- CX - 1`; aggiorna `ZF`, non `CF` |
| `0008` | `75 FB` | `JNZ 0005` | salta se `ZF=0` |
| `000A` | `A2 10 00` | `MOV [0010h],AL` | memoria `DS:0010 <- AL` |
| `000D` | `F4` | `HLT` | arresta l'esecuzione |

Anche `JNZ` misura lo spostamento dalla fine dell'istruzione di salto:

\[
0005-000A=-5=FB_{16} \quad\text{in complemento a due su 8 bit}
\]

Byte completi, 14 in tutto:

```text
B0 00 B9 04 00 04 03 49 75 FB A2 10 00 F4
```

`B9 04 00` e `A2 10 00` rendono visibile il little-endian dell'8086: la parte
meno significativa di una parola viene memorizzata per prima. `A2` e' inoltre
la codifica speciale e compatta di `MOV moffs8,AL`; non serve un byte ModRM.

## Confronto da ricordare

| domanda | 6502 | 8086 |
|---|---|---|
| quanti byte? | 13 | 14 |
| risultato | registro autonomo `A` | meta' bassa `AL` di `AX` |
| contatore | `X`, 8 bit | `CX`, 16 bit |
| somma | `ADC` include sempre `C` | `ADD` ignora il vecchio `CF` |
| ciclo | `DEX` poi `BNE` | `DEC CX` poi `JNZ` |
| indirizzo dati | zero page, un byte | offset a 16 bit relativo a `DS` |

La differenza decisiva non e' la sintassi. E' lo stato implicito coinvolto:
`ADC` legge il carry, mentre ogni accesso 8086 usa anche un registro di segmento.

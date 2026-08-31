# Leggere il programma: dal testo ai transistor

Questo documento separa quattro livelli che, guardando un listato assembly,
si confondono facilmente:

1. **sintassi dell'assembler**: punteggiatura e convenzioni accettate da NASM o
   ca65;
2. **ISA**: registri, istruzioni e byte che la CPU promette al programmatore;
3. **codifica**: come opcode e operandi vengono disposti in memoria;
4. **microarchitettura**: decoder, registri, ALU e bus che realizzano quella
   promessa.

Dire che un'istruzione e' “smart per l'elettronica” non e' un giudizio unico.
Una scelta puo' ridurre la dimensione del programma ma complicare il decoder,
oppure riusare bene l'ALU ma introdurre stato implicito difficile da seguire.
Qui la valutiamo secondo quattro domande:

| criterio | domanda concreta |
|---|---|
| codifica | richiede pochi byte? |
| decoder | i bit seguono uno schema riutilizzabile o sono un caso speciale? |
| datapath | riusa registri, ALU e percorsi gia' necessari? |
| stato implicito | dipende da flag o registri che il testo non mostra? |

## Il “rumore” che non arriva alla CPU

| testo | significato per l'assembler | byte prodotti direttamente |
|---|---|---:|
| `; commento` | ignorato fino a fine riga | 0 |
| `start:` o `loop:` | associa un nome a un indirizzo | 0 |
| `.setcpu "6502"` | abilita le regole del 6502 in ca65 | 0 |
| `.segment "CODE"` | dice al linker dove classificare il codice | 0 |
| `BITS 16` | imposta la modalita' di emissione di NASM | 0 |
| `ORG 0` | stabilisce l'origine usata nei calcoli degli indirizzi | 0 |
| spazi, maiuscole, virgola | separano token per l'assembler | 0 |
| `#` in ca65 | operando immediato: usa il valore scritto | 0 |
| `$10` in ca65 | numero esadecimale; senza `#` puo' essere un indirizzo | 0 |
| `[0x0010]` in NASM | accedi alla memoria, non al numero immediato | 0 |
| `destinazione, sorgente` | ordine degli operandi della sintassi Intel | 0 |

La CPU non vede mai la parola `loop`. Vede soltanto un displacement con segno.
Non vede `#$03`: riceve l'opcode `69` seguito dal byte `03`.

Un byte non possiede da solo un significato universale. `A2`, per esempio,
significa `LDX` immediato nel 6502, ma `MOV moffs8,AL` nell'8086. Per riconoscere
codice macchina bisogna conoscere prima **quale ISA** e, quando previsto,
**quale modalita' operativa** sta interpretando quei bit.

## Nomi dei registri

### 6502

| nome | origine del nome | funzione visibile qui |
|---|---|---|
| `A` | accumulator | contiene il risultato e comunica direttamente con molte operazioni ALU |
| `X` | index register X | in questo programma viene riusato come contatore |
| `P` | processor status | contiene tra gli altri `C`, `Z`, `N`, `V` |
| `PC` | program counter | indirizzo della prossima istruzione |

`X` non e' un “registro ciclo”: e' l'algoritmo a usarlo cosi'. Il nome descrive
la vocazione prevista dall'ISA, non impone l'uso del programmatore.

### 8086

| nome | origine del nome | relazione importante |
|---|---|---|
| `AX` | accumulator register | registro a 16 bit; `AH:AL` sono le sue due meta' da 8 bit |
| `AL` | accumulator low | byte basso di `AX`, non un registro indipendente |
| `CX` | count register | registro a 16 bit spesso favorito dalle istruzioni iterative |
| `CS:IP` | code segment : instruction pointer | insieme individuano la prossima istruzione |
| `DS` | data segment | base implicita dell'accesso `[0x0010]` |
| `FLAGS` | registro dei flag | contiene `ZF`, `CF`, `OF`, ecc. |

Chiamare un registro “accumulatore” o “contatore” e' un suggerimento storico
dell'ISA. `MOV CX,4` e `DEC CX` funzionano, ma molte altre operazioni accettano
anche registri differenti.

## 6502: istruzione per istruzione

| assembly | opcode binario | significato del mnemonico | lettura elettronica |
|---|---|---|---|
| `LDA #$00` | `A9 = 1010 1001` | **LoaD Accumulator** | Un accumulatore centrale riduce selettori e campi registro, ma concentra molte operazioni su `A`. |
| `LDX #$04` | `A2 = 1010 0010` | **LoaD X** | L'istruzione dedicata e' compatta; richiede pero' un percorso di scrittura verso `X`. |
| `CLC` | `18 = 0001 1000` | **CLear Carry** | Riusa il flip-flop `C`; un solo byte, ma serve per neutralizzare lo stato nascosto letto da `ADC`. |
| `ADC #$03` | `69 = 0110 1001` | **ADd with Carry** | Un solo sommatore fa sia somme normali sia somme multi-byte. E' ottimo riuso hardware; il prezzo e' la dipendenza implicita da `C`. |
| `DEX` | `CA = 1100 1010` | **DEcrement X** | Operazione frequente codificata in un byte; percorso specializzato ma ALU molto semplice. |
| `BNE loop` | `D0 = 1101 0000` | **Branch if Not Equal** | Non incorpora un comparatore: legge `Z`, gia' prodotto dall'istruzione precedente, e usa un piccolo offset relativo. Compatto, ma dipende implicitamente dai flag. |
| `STA $10` | `85 = 1000 0101` | **STore Accumulator** | La zero page forza a zero il byte alto dell'indirizzo: un solo byte di operando invece di due. Favorisce densita' e cicli, ma rende speciale una zona di memoria. |
| `BRK` | `00 = 0000 0000` | **BReaK** | Sul chip reale riusa gran parte del percorso degli interrupt. Nel nostro simulatore e' deliberatamente semplificato a stop. |

Una parte degli opcode 6502 segue lo schema informale `aaa bbb cc`. Per esempio,
nel gruppo ALU con `cc=01`, `aaa` contribuisce a scegliere l'operazione e `bbb`
il modo di indirizzamento:

```text
ADC immediato: 011 010 01 = 69
LDA immediato: 101 010 01 = A9
STA zero page: 100 001 01 = 85
```

E' una regolarita' utile al decoder e alla memoria umana, non una legge
universale: opcode come `CLC`, `DEX`, branch e istruzioni implicite hanno altre
famiglie e diverse eccezioni. Non si deve inventare un opcode affidandosi solo
allo schema.

## 8086: istruzione per istruzione

| assembly | opcode binario | significato del mnemonico | lettura elettronica |
|---|---|---|---|
| `MOV AL,0` | `B0 = 1011 0000` | **MOVe**, in realta' copia | `AL` e' incorporato nell'opcode: niente ModRM, codice corto; il decoder riconosce una famiglia regolare. |
| `MOV CX,4` | `B9 = 1011 1001` | copia in **Count register** | Stessa famiglia; `w=1` seleziona 16 bit e `reg=001` seleziona `CX`. Il dato occupa due byte. |
| `ADD AL,3` | `04 = 0000 0100` | **ADD** | Opcode speciale per l'accumulatore: risparmia ModRM, ma aggiunge un caso dedicato al decoder. |
| `DEC CX` | `49 = 0100 1001` | **DECrement** | `reg=001` e' dentro l'opcode. Preservare `CF` permette di decrementare un contatore senza distruggere una catena di carry, al costo di controllo selettivo dei flag. |
| `JNZ loop` | `75 = 0111 0101` | **Jump if Not Zero** | Il nibble basso codifica la condizione. Offset corto e relativo: programma denso, riuso del sommatore dell'IP, ma dipendenza implicita da `ZF`. |
| `MOV [0010h],AL` | `A2 = 1010 0010` | copia `AL` in memoria | Caso speciale `moffs8,AL`: evita ModRM, ma include offset a 16 bit e usa implicitamente `DS`. Compatto rispetto alla forma generale, meno ortogonale. |
| `HLT` | `F4 = 1111 0100` | **HaLT** | Istruzione di controllo dedicata; deve fermare il prelievo delle istruzioni finche' non arriva un evento ammesso. |

Due famiglie mostrano che i bit non sono casuali:

```text
MOV immediato in registro: 1011 w rrr
MOV AL,0  -> 1011 0 000 = B0     w=0: 8 bit,  rrr=000: AL
MOV CX,4  -> 1011 1 001 = B9     w=1: 16 bit, rrr=001: CX

DEC registro a 16 bit:    01001 rrr
DEC CX    -> 01001 001 = 49

salto condizionale corto: 0111 cccc
JNZ       -> 0111 0101 = 75
```

La regolarita' riduce alcune decisioni del decoder e consente di codificare un
registro senza un byte aggiuntivo. L'8086, tuttavia, combina queste famiglie con
molti opcode speciali, lunghezze variabili, segmenti impliciti e il byte ModRM:
ottiene programmi densi e molta flessibilita', non un decoder globalmente
semplice.

## Operandi: i byte dopo l'opcode

L'opcode dice che cosa fare e spesso quale forma di operando aspettarsi. Gli
altri byte completano l'istruzione:

```text
6502  A9 00       LDA immediato, valore $00
      D0 FA       BNE relativo, displacement -6
      85 10       STA zero page, indirizzo $10

8086  B9 04 00    MOV CX, immediato 0004 (little-endian)
      75 FB       JNZ relativo, displacement -5
      A2 10 00    MOV memoria, offset 0010 (little-endian)
```

`FA` e `FB` non sono indirizzi assoluti. Sono numeri negativi a 8 bit in
complemento a due, sommati al `PC`/`IP` che punta gia' all'istruzione seguente.

## Quindi quale CPU e' piu' “smart”?

Per questo programma non esiste un vincitore assoluto:

| scelta | vantaggio | costo concettuale o hardware |
|---|---|---|
| accumulatore 6502 | opcode corti e pochi selettori | molte operazioni obbligate a passare da `A` |
| `ADC` con carry | stesso sommatore per 8, 16 o piu' bit | `CLC` necessario quando il carry precedente non serve |
| zero page | indirizzi corti e accesso rapido | regione di memoria privilegiata |
| registri sovrapposti `AX/AH/AL` | operazioni a 8 e 16 bit sullo stesso storage | selezione e scrittura parziale piu' complesse |
| famiglie opcode 8086 | registro codificato in pochi bit | convivono con molte eccezioni e lunghezze variabili |
| segmentazione 8086 | indirizza 1 MiB usando componenti a 16 bit | stato implicito, somma segmento-offset e alias di indirizzi |

La domanda ingegneristica corretta e' quindi sempre: **smart rispetto a quale
vincolo?** Numero di transistor, piedini, byte di programma, cicli, regolarita'
del decoder, facilita' del compilatore oppure comprensibilita' umana possono
spingere verso soluzioni diverse.

## Fonti primarie da usare come arbitro

- *MCS6500 Family Programming Manual*, MOS Technology, gennaio 1976:
  <https://6502.org/documents/books/mcs6500_family_programming_manual.pdf>
- *The 8086 Family User's Manual*, Intel, ottobre 1979:
  <https://archive.org/details/Intel-The8086FamilyUsersManual1979OCR>

Il sorgente assemblato e la traccia costituiscono poi una verifica sperimentale:
il manuale stabilisce il contratto, l'assembler produce i byte e il simulatore
deve riprodurne gli effetti osservabili.

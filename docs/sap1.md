# SAP-1: arrivare alla necessità dei registri, un passo alla volta

Questo documento accompagna `src/cpu-scratch-sap1/`. L'idea non è darti una CPU
finita da studiare, ma farti **sbattere contro** ogni registro finché non è
ovvio perché esiste. Ogni `stepN` del codice è un commit che aggiunge il minimo
indispensabile per far girare il programma che lo `stepN-1` non riusciva a fare.

È la macchina **SAP-1** ("Simple As Possible", da *Digital Computer
Electronics* di Malvino) — la stessa che Ben Eater costruisce su breadboard.
La versione qui è in C, sopra le porte logiche di `src/logic/` (l'ALU userà
`adder8()`), con micro-cicli resi espliciti.

Confronto con il resto del repo:

- `src/cpu-scratch/` (toycpu) — Harvard deliberato, ma "bara": legge
  `program[pc]` e fa `acc + operand` in un colpo di C, senza mostrare i passi.
- `src/cpu-scratch-sap1/` — Von Neumann (un solo array `mem[16]`), e i passi
  micro sono visibili. Più avanti una `#define HARVARD` rifà l'esperimento di
  `docs/von-neumann-vs-harvard.md` su questa stessa macchina.


## Il formato dell'istruzione

Bus dati a 4 bit (un nibble), come l'Intel 4004. Una parola da 4 bit non può
contenere sia l'opcode sia un indirizzo, quindi la **parola istruzione è di 8
bit** = 4 bit di opcode (nibble alto) + 4 bit di operando/indirizzo (nibble
basso). Con 4 bit di indirizzo indirizzi 16 celle: `mem[0..15]`.

```
  opcode   operando
 ┌──┬──┬──┬──┬──┬──┬──┬──┐
 │ 1  0  1  0│ 0  0  1  1│   = 0xA3  =  "ADD dalla cella 3"
 └──┴──┴──┴──┴──┴──┴──┴──┘
```

I valori dei dati restano a 4 bit (0..15): per numeri più grandi servirebbero
più nibble in BCD, esattamente come nella calcolatrice Busicom del 4004.


## Tabella opcode (obiettivo finale, non tutto già implementato)

| Mnemonico | Nibble | Effetto                          | Da `step` |
|-----------|--------|----------------------------------|-----------|
| `NOP`     | `0000` | niente                           | 0 |
| `LDA a`   | `0001` | `ACC = mem[a]`                    | 0 |
| `STA a`   | `0100` | `mem[a] = ACC`                    | 1 |
| `ADD a`   | `1010` | `ACC = ACC + mem[a]`             | 2 |
| `SUB a`   | `1011` | `ACC = ACC - mem[a]`             | 2 |
| `JMP a`   | `1100` | `PC = a`                         | 1 |
| `JZ  a`   | `1101` | `if (Z) PC = a`                  | 3 |
| `OUT`     | `1110` | copia `ACC` nel registro OUT     | 0 |
| `HLT`     | `1111` | ferma il clock                   | 0 |

Perché `NOP=0000` e `HLT=1111`: la memoria non inizializzata è tutta 0 → non
fa danni; un bus flottante va a 1 (pull-up) → si ferma invece di impazzire.
Non è estetica, è sicurezza nell'encoding.


## Perché `ADD` è `1010` e non `1000`: la ragione elettronica

Per un set di 8 istruzioni su breadboard il decoder è un solo 74138 e
qualunque assegnazione va bene — lì è convenzione. Ma il criterio dei pionieri
(e del RISC-V oggi) è: **i bit dell'opcode *sono* segnali di controllo, o ci si
decodificano con due porte invece che con una lookup completa.**

L'esempio che conta qui: in un ripple-carry adder, **sottrarre = sommare il
complemento a uno di B con carry-in = 1**. Se lasci che il **bit 0 dell'opcode**
sia "inverti B + Cin=1":

```
ADD = 1010
SUB = 1011      ← differiscono nel solo bit 0
```

quel bit 0 pilota **direttamente** un banco di XOR sull'ingresso B e il
carry-in dell'adder. ADD e SUB condividono tutto il resto del datapath, zero
logica di decodifica in più. Scegli `ADD=1010 / SUB=1000` e butti via questo.

Stesso principio sui bit alti: raggruppare (`ALU = 10xx`, `salti = 11xx`,
`load/store = 0xxx`) rende "è un'operazione ALU?" un AND a 2 ingressi invece di
un decode a 8 vie. In `step2` vedrai il bit 0 usato davvero così.


## I registri, e la catena di "si rompe perché"

Con **solo PC + ACC** non si va da nessuna parte. Ogni riga di questa tabella
è uno `stepN`: parti dalla colonna sinistra, provi la colonna centrale, va in
pezzi, sei costretto ad aggiungere la colonna destra.

| Parti con | Provi a… | Si rompe perché | Costretto ad aggiungere |
|---|---|---|---|
| PC + ACC + memoria, fetch "magico" | `LDA` / `OUT` / `HLT` | (funziona: `step0`) | — |
| idem | `ADD a` | l'adder ha **due** ingressi contemporanei; ACC è uno, l'uscita RAM è transitoria e combinatoria: ti serve stabile finché la somma non è latchata | **B** (latch operando → ALU 2) — `step2` |
| ma prima ancora: il fetch "magico" è una bugia | eseguire l'istruzione **dopo** averla presa | l'indirizzo per leggere l'**istruzione** e quello per leggere il **dato** ti servono in istanti diversi sullo stesso bus indirizzi | **MAR** — `step1` |
| + MAR | usare l'operando durante l'execute | appena piloti il MAR per l'operando, l'opcode **sparisce** dal bus | **IR** — `step1` |
| + IR + B | `JZ loop` | il salto testa un risultato calcolato **prima**, ma ACC nel frattempo cambia | **flag Z** (latchato dall'ALU) — `step3` |
| + Z | `a[i]` con `i` a runtime | l'operando è dentro l'IR, fisso: per cambiarlo dovresti **riscrivere l'istruzione in memoria** (auto-modificante — quello che facevano davvero sul Manchester Mark 1 nel 1949) | **registro indice** — step futuro |
| + indice | subroutine annidate | l'indirizzo di ritorno si sovrascrive | **SP** — step futuro |

**Storicamente:** il nucleo (PC, IR, MAR/MDR, ACC) era già teorizzato
top-down — von Neumann, *First Draft on the EDVAC* (1945), e Burks–Goldstine–
von Neumann, *Preliminary discussion of the logical design…* (1946): gli
"organi" sono nominati e **argomentati dalla necessità**. Tutto ciò che sta
sopra (indice, flag, SP, register file) è stato scoperto empiricamente negli
anni '50–'60 sbattendoci contro. Questo lab ripercorre la seconda parte.


## Il micro-ciclo (T-states) — obiettivo di `step1`

Un'istruzione non è atomica: è una sequenza di trasferimenti su bus, scanditi
dal clock. In `step0` sono nascosti; da `step1` diventano espliciti.

```
FETCH  (uguale per ogni istruzione)
  T1   PC  → MAR                 ; "voglio leggere all'indirizzo del PC"
  T2   mem[MAR] → IR ; PC++      ; carico l'istruzione, avanzo il contatore
  T3   IR.operando → MAR         ; preparo l'indirizzo dell'operando

EXECUTE (dipende dall'opcode in IR)
  LDA:  T4  mem[MAR] → ACC
  ADD:  T4  mem[MAR] → B         ; T5  ALU(ACC,B) → ACC ; flag → Z
  STA:  T4  ACC → mem[MAR]
  JMP:  T4  IR.operando → PC
  OUT:  T4  ACC → OUT
  HLT:  T4  ferma il clock
```

Contare i T-state di ogni istruzione = contare i cicli di clock: è da qui che
nasce la tabella dei "cicli per istruzione" di ogni CPU reale.


## Lo `step0` che stai per usare

`src/cpu-scratch-sap1/` contiene **solo `step0`**:

- registri: **PC (4 bit) e ACC (4 bit)**. Basta.
- fetch "magico": `sap1.c` legge `mem[pc]` in un colpo e spacchetta i nibble.
  Non c'è MAR, non c'è IR. È una semplificazione **che verrà smontata in
  `step1`**.
- istruzioni funzionanti: `NOP`, `LDA a`, `OUT`, `HLT`.
- `ADD` è nella tabella opcode **ma non è implementabile**: la `switch` la
  intercetta, stampa il motivo (serve un secondo registro per l'ALU) e ferma
  la macchina con un fault. È il muro contro cui devi sbattere.

```sh
make -C src/cpu-scratch-sap1 run     # dentro make shell
# oppure dalla root:
make sap1
```

Output atteso: la macchina esegue `LDA` e `OUT` (stampa un valore), poi arriva
ad `ADD` e si ferma con:

```
FAULT @pc=2: ADD richiede ACC e un secondo operando nell'ALU contemporaneamente.
             ACC ce l'hai; il secondo no. Serve il registro B → vai a step2.
             (e prima ancora servono MAR/IR per il fetch onesto → step1)
```

Quando quel messaggio ti sembra ovvio, sei pronto per `step1`.

# C → assembly: cosa aspettarsi dal compilatore

Obiettivo di questa cartella: prendere confidenza con la traduzione C →
assembly generata da gcc, capendo *perché* il compilatore scrive quello che
scrive, non solo *cosa* scrive.

## Comandi

```sh
make c2asm-o0   # dalla root del repo, dentro il container
make c2asm-o2
```

oppure a mano dentro il container:

```sh
cd c-to-asm
gcc -S -O0 -fverbose-asm example.c -o example.O0.s
gcc -S -O2 -fverbose-asm example.c -o example.O2.s
diff example.O0.s example.O2.s
objdump -d -M intel <binario>   # per vedere sintassi Intel invece di AT&T
```

`-fverbose-asm` aggiunge commenti che legano ogni istruzione alla variabile C
corrispondente: è il modo più veloce per leggere l'output senza impazzire.

## Cosa aspettarsi a `-O0` (nessuna ottimizzazione)

- **Prologue/epilogue standard**: ogni funzione inizia con
  `push %rbp; mov %rsp,%rbp; sub $N,%rsp` e finisce con `leave; ret`. È lo
  stack frame classico: `%rbp` punta alla base del frame corrente, le
  variabili locali stanno a offset negativi da lì.
- **Calling convention (System V AMD64 ABI)**: i primi 6 argomenti interi
  passano nei registri, in ordine `%rdi, %rsi, %rdx, %rcx, %r8, %r9`
  (nelle varianti a 32 bit `%edi, %esi, ...`). Non c'è push degli argomenti
  sullo stack a meno che non siano più di 6 o troppo grandi.
- **Ogni variabile locale ha un indirizzo di memoria vero**: anche `total` o
  `i` vengono scritti e riletti dallo stack ad ogni uso, perché a `-O0` il
  compilatore non tiene nulla "solo in un registro" — questo rende il codice
  lento ma facile da mettere in corrispondenza 1:1 con il sorgente (utile per
  imparare, pessimo in produzione).
- **Ogni chiamata è una `call` vera**, con salvataggio dei registri
  caller-saved se servono dopo la chiamata.

## Cosa aspettarsi a `-O2`

- **Register allocation**: le variabili locali vivono nei registri il più
  possibile; lo stack frame può sparire quasi del tutto (frame pointer
  omission: niente `push %rbp`, si usa `%rsp` direttamente).
- **Inlining**: `call_twice` probabilmente non contiene più nessuna `call
  add` — il corpo di `add` viene copiato inline due volte e poi
  ulteriormente semplificato algebricamente.
- **Loop transformation**: `sum_loop` può essere riconosciuto come somma
  aritmetica (Gauss: `n*(n-1)/2`) e sostituito con un calcolo a tempo
  costante, oppure vettorizzato con istruzioni SSE/AVX se non viene
  semplificato algebricamente. Non dare per scontato che il ciclo "letterale"
  sopravviva.
- **Struct piccole per registro**: `Point` (due `int`, 8 byte totali) viene
  spesso impacchettata in un singolo registro a 64 bit invece di passare per
  la memoria — vedi come cambia `make_point`/`dot` rispetto a `-O0`.

## Un esercizio guidato

1. Genera `example.O0.s` e trova a mano, riga per riga, dove sta `total` e
   dove sta `i` in `sum_loop` (che offset da `%rbp`?).
2. Genera `example.O2.s` e verifica se `sum_loop` è stato trasformato in
   formula chiusa. Se sì, capisci perché è una trasformazione *sempre*
   valida per questo codice (nessun overflow o comportamento indefinito che
   la renda scorretta — occhio che con `int` un overflow è UB, quindi il
   compilatore ha licenza di assumere che non accada).
3. Compila con `objdump -d -M intel` un binario compilato normalmente
   (`gcc -O0 -o example.bin example.c` — serve una `main` se vuoi eseguirlo,
   altrimenti limitati a ispezionare l'oggetto con `objdump -d
   example.o` dopo `gcc -c`) e confronta la sintassi Intel con quella AT&T
   di `-S`: stesso codice, notazione diversa (Intel: `mov eax, ebx`; AT&T:
   `mov %ebx, %eax` — l'ordine operandi è invertito).
4. Cambia `int` in `long` in `sum_loop` e rigenera: guarda come cambiano le
   istruzioni (`addl` → `addq`, registri a 32 → 64 bit).

Questo stesso esercizio — leggere cosa il compilatore *effettivamente* fa,
non cosa "ci si aspetterebbe" — è l'abitudine che serve poi per capire bene
gli emulatori 6502/8086 in `src/emulators/`: anche lì il gioco è "guarda i
byte, guarda cosa il processore fa davvero con quei byte".

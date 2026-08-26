# Assembly 6502 (cc65, target Atari 8-bit)

## Build

```sh
# asm puro, sintassi ca65
cl65 -t atari -o hello.xex hello.s
atari800 -nobasic hello.xex

# oppure via make dalla root del repo:
make asm-6502-hello
make atari-run
```

`atari800` apre una vera finestra SDL/OpenGL: dentro il container serve un
display (X11 forwarding sull'host, o esegui `atari800` fuori dal container
puntando al file `.xex` generato). Se preferisci una controprova via
compilatore C (comoda anche solo per vedere l'asm generato da `cl65`):

```sh
cl65 -t atari -o hello_c.xex hello_c.c
atari800 -nobasic hello_c.xex

# solo per vedere l'asm generato, senza linkare:
cl65 -t atari -S hello_c.c -o hello_c.s
cat hello_c.s
```

## Perché il 6502 come primo processore "vero"

- 3 registri a 8 bit (A, X, Y), nessuna pipeline, nessuna cache: ogni
  istruzione si legge e si capisce in isolamento.
- La **zero page** (indirizzi `$00`–`$FF`) fa da "banco di registri
  aggiuntivo": accedervi costa un ciclo in meno che accedere alla memoria
  normale, e molte modalità di indirizzamento esistono solo per la zero
  page (`zp,X`, `(zp),Y`, `(zp,X)`). È la prima cosa strana rispetto a x86.
- Nessuna moltiplicazione/divisione hardware: se il compilatore C deve fare
  `a * b`, genera una subroutine di shift-and-add. Vale la pena guardarla
  una volta in `hello_c.s` con un esempio che moltiplica.
- Stesso processore (o quasi) dietro Atari 800XL, Commodore 64, Apple II,
  NES, BBC Micro: quello che impari qui si porta ovunque.

## Prossimi passi naturali

1. Riscrivi `hello.s` usando direttamente la routine CIO del sistema
   operativo Atari (`CIOV = $E456`) invece degli helper cc65, per capire
   com'è fatta davvero un'interfaccia I/O "a metallo nudo" anni '80.
2. Prova a leggere il joystick (`STICK0` in zero page, `$0278`) e muovere un
   carattere sullo schermo: è il primo passo verso `games/atari800xl/`.
3. Confronta `hello_c.s` a `-O0` (default cc65) con l'output di
   `c-to-asm/` per x86: stessa domanda, "cosa fa il compilatore con le mie
   variabili locali", risposta molto diversa (qui quasi tutto passa per
   zero page, non per uno stack frame).

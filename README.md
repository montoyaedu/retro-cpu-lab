# retro-cpu-lab

Sandbox Linux (Docker) per: assembly su architetture storiche (6502,
8086/8088, avviare anche il 4004), costruire una CPU da porte logiche
simulate in C, capire cosa genera un compilatore C, e fare i primi passi
di OS-dev — tutto isolato dall'host, tutto riproducibile.

## Avvio rapido

```sh
make build     # costruisce l'immagine (una volta, o quando cambia il Dockerfile)
make shell     # entra nel container con una shell interattiva
```

Dentro la shell hai: `gcc`/`gdb`/`make`/`cmake` (C nativo), `nasm` (asm x86),
`cc65` (`ca65`/`cl65`/`ld65`, asm e C per 6502), `qemu-system-i386` (per
boot sector e toy OS), `atari800` (emulatore Atari 8-bit per testare i
giochi in asm 6502).

Ogni sottosistema ha anche un target `make` diretto dalla root (vedi sotto),
cosi' non serve entrare nella shell per le prove veloci.

## Struttura del repo

```
src/logic/          porte logiche simulate in C (NAND -> tutto il resto)
src/cpu-scratch/     CPU giocattolo Harvard, costruita sopra src/logic/
src/cpu-scratch-sap1/ CPU SAP-1 (Von Neumann), costruita per step: ogni step
                     aggiunge il registro minimo che lo step prima non aveva
                     (vedi docs/sap1.md)
src/emulators/
  mos6502/           emulatore 6502: alcuni opcode gia' implementati e testati
  i8086/             emulatore 8086: primo sottoinsieme eseguibile e testato
  i4004/             scheletro + roadmap (decoder da scrivere)
c-to-asm/            C -> asm x86-64, cosa aspettarsi da gcc a -O0/-O2
asm/6502/            hello world in ca65, target Atari 8-bit
asm/x86/             hello world in nasm, modalita' reale 16 bit
osdev/x86-toy-os/    bootloader minimo, avviabile in qemu
games/atari800xl/    roadmap per scrivere un gioco 6502 vero
docs/                von Neumann vs Harvard, roadmap generale del progetto
```

## Target `make` principali

| Comando               | Cosa fa                                                        |
|------------------------|-----------------------------------------------------------------|
| `make build`            | costruisce l'immagine Docker                                    |
| `make shell`            | shell interattiva nel container                                 |
| `make logic`            | compila ed esegue il test delle porte logiche                   |
| `make sap1`             | esegue la CPU SAP-1 step0 (si ferma su ADD: e' voluto)          |
| `make c2asm-o0` / `-o2` | genera e stampa l'assembly di `c-to-asm/example.c`               |
| `make asm-x86-hello`    | assembla `asm/x86/hello.asm` con nasm e mostra i byte macchina    |
| `make asm-6502-hello`   | compila `asm/6502/hello.s` con cc65 (target Atari)                |
| `make compare-asm-01`   | esegue lo stesso programma su 6502 e 8086 simulati                |
| `make atari-run`        | esegue il .xex risultante in `atari800`                          |
| `make boot-hello` / `make osdev-run` | assembla e avvia il bootloader in qemu               |

Per le CPU giocattolo e gli emulatori, dentro `make shell`:

```sh
make -C src/cpu-scratch run
make -C src/emulators/mos6502 run
make -C src/emulators/i8086 run
```

## Da dove iniziare

Se non sai da dove partire: `docs/roadmap.md` propone un ordine (porte
logiche → CPU giocattolo → C-to-asm → asm 6502/x86 → riempire gli
emulatori → OS-dev → giochi), ma ogni cartella ha il suo README ed e'
autosufficiente — salta pure dove ti interessa di piu' oggi.

`docs/von-neumann-vs-harvard.md` collega la teoria (le due architetture) a
cosa trovi concretamente nel repo (6502/8086 = Von Neumann, la CPU
giocattolo in `src/cpu-scratch/` = Harvard deliberato, per confronto).

Per riprendere l'assembly confrontando due CPU, inizia da
`labs/asm-compare/01-repeated-addition/worksheet.md`: prima compila la traccia
su carta, poi `make compare-asm-01` assembla i sorgenti reali e li esegue nei
due simulatori.

## Vedere la finestra di atari800 (macOS)

`atari800` apre una vera finestra SDL/OpenGL, che su macOS richiede XQuartz
(Docker Desktop non condivide il socket X11 dell'host come su Linux). Tutto
il resto del repo gira headless senza bisogno di questo passo — vedi
`docs/x11-on-macos.md` solo se vuoi vedere l'emulatore Atari a schermo.

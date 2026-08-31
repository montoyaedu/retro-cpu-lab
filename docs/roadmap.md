# Roadmap del laboratorio

Ordine consigliato, ma non vincolante — ogni cartella e' indipendente e ha il
suo README.

## 1. Scaldare i muscoli (gia' pronto e testato in questo repo)

- `src/logic/`: porte logiche da NAND, latch, adder — `make logic`
- `src/cpu-scratch/`: CPU giocattolo Harvard sopra le porte logiche —
  `docker compose run --rm lab bash -c "make -C src/cpu-scratch run"`
- `src/cpu-scratch-sap1/`: CPU SAP-1 costruita per step, ogni step aggiunge il
  registro minimo che serviva — `make sap1` (parti da qui e da `docs/sap1.md`
  se vuoi *sentire* perche' esistono MAR/IR/B/flag)
- `c-to-asm/`: C → asm x86-64, cosa aspettarsi da `-O0`/`-O2` — `make
  c2asm-o0`, `make c2asm-o2`
- `docs/von-neumann-vs-harvard.md`: le due architetture, dove si vedono nel
  repo, un esperimento da fare

## 2. Assembly "vero" su hardware storico

- `asm/6502/`: hello world in ca65 per Atari 8-bit — `make asm-6502-hello`,
  `make atari-run`
- `asm/x86/`: hello world in nasm, modalita' reale 16 bit — `make
  asm-x86-hello`

## 3. Emulatori da costruire un opcode alla volta

- `src/emulators/mos6502/`: gia' esegue LDA/LDX/STA/TAX/INX/DEX/CLC/ADC/
  JMP/BNE/BRK —
  aggiungi CMP, i branch mancanti (BEQ/BCC/BCS/...), le altre modalita' di
  indirizzamento (`zp,X`, `abs,X`, `(zp),Y`...), poi prova a far girare
  l'output di `cl65` da `asm/6502/hello.s` dentro il tuo stesso emulatore
  invece che in `atari800`.
- `src/emulators/i8086/`: esegue il sottoinsieme usato dal primo laboratorio
  comparativo (`MOV AL/CX,imm`, `ADD AL,imm`, `DEC CX`, `JNZ`,
  `MOV moffs8,AL`, `HLT`). Prossimo passo: aggiungere solo gli opcode richiesti
  dal laboratorio successivo, poi arrivare a `asm/x86/hello.asm`.
- `src/emulators/i4004/`: solo stato macchina + roadmap in `cpu.h`. Il piu'
  primitivo e istruttivo: 4 bit, 3 livelli di stack hardware, niente di
  comodo.

## 4. OS-dev in sandbox

- `osdev/x86-toy-os/`: bootloader che stampa un messaggio — `make
  boot-hello`. Prossimi passi gia' elencati nei commenti di `boot.asm`:
  stage2 via INT 13h, modalita' protetta, IDT minimale, salto in C.

## 5. Giochi

- `games/atari800xl/`: roadmap dettagliata nel suo README, si parte da
  `asm/6502/hello.s`.

## Idee per estensioni future (non ancora scaffoldate)

- Un secondo target 6502 oltre Atari: Commodore 64 (`cc65 -t c64`) o NES
  (richiede un mapper e un formato .nes, piu' lavoro ma stesso 6502).
- Un piccolo assemblatore 6502 scritto da zero in C (invece di usare ca65),
  per capire *come* un assemblatore traduce mnemonici in byte — utile
  complemento a "capire cosa genera il compilatore C" in `c-to-asm/`.
- Confronto Harvard "vero" con un microcontrollore reale: se disponibile,
  un emulatore AVR minimale accanto a `src/cpu-scratch/` (vedi nota in
  `docs/von-neumann-vs-harvard.md`).
- Un debugger a schermo per `src/emulators/mos6502/` (dump registri +
  memoria +disassembly ad ogni step), utile sia per implementare gli
  opcode mancanti sia come esercizio C a se stante.

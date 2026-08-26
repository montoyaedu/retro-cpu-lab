# Von Neumann vs Harvard: dove si vede nella pratica

## Le due architetture

- **Von Neumann**: un solo spazio di indirizzamento, un solo bus, per
  istruzioni e dati. Il programma è dati come tutto il resto: può essere
  letto, scritto, modificato a runtime. Vantaggio: semplicità e flessibilità
  (self-modifying code, caricamento dinamico). Svantaggio: CPU e memoria
  competono sullo stesso bus (bottleneck di Von Neumann), e un bug può
  scrivere sopra il codice per errore.
- **Harvard**: due spazi separati (memoria programma e memoria dati), spesso
  due bus fisici distinti. Vantaggio: si può leggere l'istruzione corrente e
  un dato nello stesso ciclo (più banda, pipeline più semplice); il codice è
  intrinsecamente protetto da scritture accidentali. Svantaggio: niente
  codice auto-modificante, e il programma deve stare in uno spazio separato
  (spesso più piccolo) dai dati.

## Dove le trovi in questo repo

- **6502 (Atari 800XL, C64, NES) → Von Neumann puro.** Un solo spazio di
  memoria a 16 bit (64 KB), zero page compresa: codice, stack, dati, I/O
  memory-mapped, tutto nello stesso spazio. Questo è anche perché il
  self-modifying code era una tecnica comune (e a volte necessaria) sui
  giochi Atari/C64: si scriveva l'operando di un'istruzione a runtime per
  risparmiare cicli. Prova a farlo in `games/atari800xl/` una volta preso
  confidenza.
- **8086/8088 → Von Neumann, con segmentazione.** Stesso spazio per codice e
  dati, ma diviso in segmenti da 64 KB indirizzati con coppie
  segmento:offset (`CS:IP` per il codice, `DS`/`ES`/`SS` per i dati). Non è
  Harvard: puoi comunque, con l'indirizzamento giusto, scrivere nel segmento
  di codice. La segmentazione è un problema di *organizzazione* dello spazio
  di indirizzamento, ortogonale a Von Neumann/Harvard.
- **Intel 4004 → Von Neumann limitato.** Bus dati a 4 bit multiplexato per
  indirizzi e dati insieme (ancora più "un bus unico" del solito): il primo
  microprocessore commerciale, pensato per una calcolatrice, non per un
  computer general-purpose.
- **La maggior parte dei microcontrollori moderni (AVR, molti ARM Cortex-M,
  PIC) → Harvard, o "Harvard modificato".** Program flash e RAM dati sono
  spazi separati. Se in futuro vuoi confrontare, un piccolo emulatore AVR (o
  anche solo leggerne il datasheet) accanto al 6502 rende la differenza
  molto concreta: prova a scrivere lo stesso "self-modifying trick" su
  entrambi e guarda dove fallisce.
- **La CPU x86-64 moderna dentro il container Docker → Harvard a livello di
  cache, Von Neumann a livello di modello di programmazione.** L'istruzione
  e i dati vivono nello stesso spazio di indirizzamento virtuale (Von
  Neumann, quello che vede il tuo programma C), ma fisicamente la cache L1
  è separata in I-cache e D-cache (Harvard) proprio per il motivo di sopra:
  leggere istruzione e dato nello stesso ciclo. Questo è un buon esempio di
  come le due architetture non siano mutuamente esclusive: si mescolano a
  livelli diversi dello stack hardware.

## Un esperimento da fare in questo repo

1. In `src/emulators/mos6502/` (Von Neumann): scrivi un piccolo programma che
   scrive dei byte immediatamente prima del program counter e poi ci salta,
   eseguendoli come istruzioni appena scritte. Se il tuo emulatore modella
   correttamente la memoria unificata, funziona.
2. Prova a immaginare (o implementare) lo stesso esperimento su un modello
   Harvard giocattolo in `src/cpu-scratch/`: tieni `program[]` e `data[]`
   come due array C separati, e nota che scrivere in `data[]` non ha alcun
   modo di raggiungere `program[]` — l'architettura stessa lo impedisce, non
   serve un controllo esplicito.

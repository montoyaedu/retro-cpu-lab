# Giochi per Atari 800XL

Punto di partenza: `asm/6502/hello.s` e `asm/6502/hello_c.c` (build system
identico: `cl65 -t atari`, run in `atari800`).

## Roadmap per il primo gioco vero

1. **Output testo con controllo posizione**: usa i cursor control codes di
   Atari OS o CIO diretto per posizionare testo sullo schermo (niente
   grafica ancora, solo "muovere una @ con la tastiera").
2. **Leggere l'input**: `STICK0` (`$0278`) per il joystick in porta 1,
   oppure `CH` (`$02FC`) per l'ultimo tasto premuto. Fai muovere un
   carattere con il joystick: e' il game loop minimo (leggi input →
   aggiorna stato → disegna → ripeti), la stessa struttura di qualsiasi
   gioco su qualunque hardware, da Atari a oggi.
3. **Display list custom (ANTIC)**: quando il testo standard va stretto,
   il passo successivo e' scrivere una display list ANTIC a mano per
   scegliere la modalita' grafica (es. modalita' 4/5 a caratteri
   ridefiniti, o una modalita' bitmap) — qui inizia la parte "hardware
   Atari" vera e propria, distinta dal 6502 puro.
4. **Player/Missile graphics (sprite hardware)**: l'Atari 8-bit ha sprite
   hardware nativi (4 "player" + 4 "missile"): muoverli e' un registro
   scritto in un ciclo, non un blit software. E' uno dei motivi per cui
   l'Atari 8-bit girava giochi fluidi con un 6502 a 1.79 MHz.
5. **Timing col VBLANK**: sincronizza il game loop con l'interrupt verticale
   (VBI) invece che con un ciclo libero, per un frame rate stabile — lo
   stesso principio di ogni game loop moderno ("vsync"), qui in forma
   minimale e ispezionabile.

Ogni passo puo' restare un file `.s` separato in questa cartella
(`01_move_char.s`, `02_display_list.s`, `03_pmg.s`, ...): tienili numerati
per vedere la progressione.

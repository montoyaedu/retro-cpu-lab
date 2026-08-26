# Far vedere la finestra di atari800 (e altre GUI) su macOS

Docker Desktop per Mac gira in una VM Linux nascosta e **non** condivide il
socket X11 dell'host come farebbe Docker su Linux nativo: bisogna passare da
un server X11 vero, XQuartz, raggiunto via rete (TCP), non via file socket.

## 1. Installa XQuartz (una volta sola)

```sh
brew install --cask xquartz
```

**Importante**: dopo l'installazione serve un **logout/login** (o riavvio)
perché macOS registri XQuartz come gestore di default per le app X11.

## 2. Abilita le connessioni di rete in XQuartz

Apri XQuartz (Spotlight → "XQuartz", oppure si apre da solo alla prima app
X11 lanciata), poi:

`XQuartz` (menu in alto) → `Preferences` → tab `Security` → spunta
**"Allow connections from network clients"**.

Poi **riavvia XQuartz** perché la modifica abbia effetto (chiudilo del tutto,
riaprilo).

## 3. Autorizza Docker a connettersi al tuo display

Ogni volta che apri una nuova sessione (o mettilo in `~/.zshrc` se lo usi
spesso):

```sh
IP=$(ipconfig getifaddr en0)   # o en1/altra interfaccia se non usi Wi-Fi/Ethernet su en0
xhost + "$IP"
export DISPLAY="$IP:0"
```

Verifica che XQuartz sia raggiungibile prima di lanciare emulatori pesanti:

```sh
docker run --rm -e DISPLAY=$DISPLAY --network host alpine sh -c \
  "apk add --no-cache xeyes >/dev/null && xeyes"
# (su Mac --network host non isola le porte come su Linux, ma il container
# comunque deve raggiungere $IP:6000 — se xeyes non appare, il problema e'
# qui, non in atari800)
```

Se preferisci non fare il test con un container temporaneo, va bene anche
solo lanciare direttamente `make shell` e provare `atari800` (passo 4): se
la finestra non appare, il problema e' quasi sempre `xhost`/`DISPLAY`
lasciati indietro dai passi precedenti.

## 4. Esegui il laboratorio

```sh
cd ~/ethiclab/retro-cpu-lab
DISPLAY=$DISPLAY make shell
```

(il `docker-compose.yml` gia' propaga `$DISPLAY` dall'host; se lo lasci
vuoto usa `host.docker.internal:0` come fallback, ma su Mac e' piu'
affidabile passare esplicitamente l'IP come sopra).

Dentro la shell del container:

```sh
cd asm/6502
cl65 -t atari -o hello.xex hello.s
atari800 -nobasic hello.xex
```

Dovresti vedere la finestra dell'emulatore Atari 8-bit con il messaggio
stampato a schermo. Premi F9 (o chiudi la finestra) per uscire da atari800.

## Se qualcosa non va

- **Finestra nera o non appare**: quasi sempre `xhost`/`DISPLAY` non
  impostati correttamente, oppure hai cambiato rete (l'IP di `en0` e'
  cambiato) — ripeti il passo 3.
- **"Can't open display"**: XQuartz non ha "Allow connections from network
  clients" abilitato (passo 2), o non e' stato riavviato dopo averlo
  abilitato.
- **Va bene anche senza vedere la finestra**: tutto il resto del repo
  (porte logiche, CPU giocattolo, emulatore 6502, C-to-asm, nasm, qemu per
  il bootloader) funziona in modalita' completamente headless, senza
  bisogno di X11 — questo setup serve solo per *vedere* l'Atari 8-bit
  girare via SDL.

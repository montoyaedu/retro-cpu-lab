#!/bin/sh
# gui-shell.sh — avvia un framebuffer X virtuale (Xvfb) + un server VNC
# (x11vnc) dentro il container, poi apre una shell con DISPLAY gia'
# impostato su quel framebuffer.
#
# Perche' non X11 di rete verso l'host: XQuartz su macOS non supporta i
# context OpenGL "core profile" che Mesa richiede di default via GLX
# indiretto (limite noto della sua implementazione GLX, non risolvibile
# lato client) — qualunque programma SDL2/OpenGL come atari800 fallisce
# con "BadValue ... X_GLXCreateContext". Con Xvfb, invece, Mesa fa tutto
# il lavoro OpenGL in locale nel container via software rendering
# (llvmpipe): non c'e' nessuna negoziazione GLX di rete, e solo i pixel
# gia' renderizzati attraversano la rete come video VNC.
#
# Uso: dalla root del repo, `make gui-shell` (vedi Makefile), poi sul Mac:
#   open vnc://localhost:5901
# (Screen Sharing e' gia' incluso in macOS, non serve installare nulla)

set -e

DISPLAY_NUM=":99"
VNC_PORT="5901"

echo "Avvio Xvfb su ${DISPLAY_NUM} (1024x768x24)..."
Xvfb "$DISPLAY_NUM" -screen 0 1024x768x24 &
XVFB_PID=$!

# Aspetta che il socket X sia pronto invece di un sleep fisso a occhio.
for i in $(seq 1 20); do
    if [ -e "/tmp/.X11-unix/X${DISPLAY_NUM#:}" ]; then
        break
    fi
    sleep 0.5
done

export DISPLAY="$DISPLAY_NUM"

# Screen Sharing di macOS si blocca su "Connecting..." con l'autenticazione
# "None" di x11vnc (bug noto di compatibilita' tra Apple e VNC "puro"):
# serve una password vera perche' negozi il tipo di sicurezza "VNC
# Authentication" che Apple gestisce correttamente. E' comunque solo un
# container isolato, non esposto oltre 127.0.0.1 (vedi docker-compose.yml).
VNC_PASSWD="retrocpu"
mkdir -p /root/.vnc
x11vnc -storepasswd "$VNC_PASSWD" /root/.vnc/passwd >/dev/null

echo "Avvio x11vnc sulla porta ${VNC_PORT}..."
x11vnc -display "$DISPLAY_NUM" -rfbport "$VNC_PORT" -forever -shared \
    -rfbauth /root/.vnc/passwd -quiet -bg -o /tmp/x11vnc.log

echo
echo "Pronto. Sul tuo Mac apri: open vnc://localhost:${VNC_PORT}"
echo "Password VNC: ${VNC_PASSWD}"
echo "(oppure un client VNC qualsiasi puntato a localhost:${VNC_PORT})"
echo

exec bash

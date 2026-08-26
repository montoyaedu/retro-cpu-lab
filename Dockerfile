# retro-cpu-lab — sandbox Linux per architetture storiche, assembler, C, OS-dev
#
# Contiene:
#  - toolchain C nativa (gcc, gdb, make, cmake, binutils) per compilare ed
#    ispezionare l'assembly generato (gcc -S, objdump -d)
#  - nasm per assembly x86 (8086/8088 in modalita' reale, boot sector, toy OS)
#  - cc65 (ca65/cl65/ld65) per assembly e C 6502, con target Atari 8-bit
#  - qemu (system-i386/x86_64) per eseguire boot sector e piccoli OS
#  - atari800, l'emulatore dell'Atari 800XL, per testare i giochi in asm/C
#    (non esiste come pacchetto Debian: viene compilato da sorgente qui sotto)
#  - SDL2 dev, utile se si vuole scrivere un proprio emulatore con I/O grafico
#  - Xvfb + x11vnc, per vedere le GUI (es. la finestra di atari800) via VNC
#    invece che X11 di rete: piu' semplice e robusto di un X server esterno
#    (XQuartz su macOS non supporta i context OpenGL "core profile" che
#    Mesa richiede di default via GLX indiretto — un limite noto, non
#    risolvibile lato client). Con Xvfb, Mesa fa tutto in locale nel
#    container (software rendering via llvmpipe) e solo i pixel finali
#    attraversano la rete come video VNC.
#
# Il container e' pensato come ambiente isolato e usa-e-getta: si monta la
# working copy del repo e si lavora dentro, senza toccare l'host.

FROM debian:bookworm-slim

ENV DEBIAN_FRONTEND=noninteractive

# Il mirror "live" deb.debian.org puo' essere in mezzo a una risincronizzazione
# (apt lo segnala lui stesso: "Mirror sync in progress?"), che si manifesta
# con pacchetti diversi corrotti/troncati ad ogni tentativo, su IP diversi
# della stessa CDN: non e' un problema della rete locale, e' lo stato
# temporaneo dell'archivio. Fix robusto: usare uno snapshot immutabile di
# snapshot.debian.org invece del mirror live (la data e' quella che
# l'immagine base gia' referenzia in .sources, quindi esiste di sicuro).
RUN sed -i \
    -e 's|URIs: http://deb.debian.org/debian$|URIs: http://snapshot.debian.org/archive/debian/20260824T000000Z|' \
    -e 's|URIs: http://deb.debian.org/debian-security$|URIs: http://snapshot.debian.org/archive/debian-security/20260824T000000Z|' \
    /etc/apt/sources.list.d/debian.sources \
    && echo 'Acquire::Check-Valid-Until "false";' > /etc/apt/apt.conf.d/10no-check-valid \
    && echo 'Acquire::ForceIPv4 "true";' > /etc/apt/apt.conf.d/99force-ipv4 \
    && echo 'Acquire::Retries "5";' > /etc/apt/apt.conf.d/80retries

# Il mirror deb.debian.org (via CDN Fastly) a volte serve pacchetti
# corrotti/troncati in modo intermittente: ripetiamo l'intero
# update+install fino a 5 volte prima di arrenderci, invece di affidarci
# al solo retry per-file di apt (insufficiente quando cambia il file che
# fallisce ad ogni tentativo).
RUN success=0; \
    for i in $(seq 1 10); do \
        if apt-get update && apt-get install -y --no-install-recommends \
            build-essential \
            gdb \
            make \
            cmake \
            binutils \
            nasm \
            qemu-system-x86 \
            cc65 \
            libsdl2-dev \
            libpng-dev \
            zlib1g-dev \
            autoconf \
            automake \
            libtool \
            pkg-config \
            xxd \
            vim \
            less \
            git \
            ca-certificates \
            python3 \
            xvfb \
            x11vnc; \
        then success=1; break; \
        else echo "apt-get install attempt $i failed, retrying..."; sleep 5; \
        fi; \
    done; \
    rm -rf /var/lib/apt/lists/*; \
    [ "$success" = "1" ]

# atari800 non e' pacchettizzato su Debian: lo compiliamo da sorgente.
# "default" autodetect SDL (che abbiamo installato con libsdl2-dev) — non
# esiste piu' un target "sdl" a se stante nelle versioni recenti. Non va
# confuso con hatari/aranym, che emulano l'Atari ST a 68000, tutt'altra
# macchina.
RUN git clone --depth 1 https://github.com/atari800/atari800.git /tmp/atari800 \
    && cd /tmp/atari800 \
    && ./autogen.sh \
    && ./configure --target=default \
    && make -j"$(nproc)" \
    && make install \
    && rm -rf /tmp/atari800

WORKDIR /work

# Shell interattiva di default: si entra e si lavora.
CMD ["/bin/bash"]

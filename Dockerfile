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
#
# Il container e' pensato come ambiente isolato e usa-e-getta: si monta la
# working copy del repo e si lavora dentro, senza toccare l'host.

FROM debian:bookworm-slim

ENV DEBIAN_FRONTEND=noninteractive

# Il mirror CDN di deb.debian.org (Fastly) serve, su alcuni file specifici,
# byte sbagliati/troncati in modo riproducibile via IPv6 (osservato
# identico su reti diverse: stesso file, stessa dimensione errata) — un
# problema del path di rete verso quell'edge, non del pacchetto in se'.
# Forzare IPv4 lo evita. In aggiunta: niente pipelining HTTP1.1, niente
# cache, piu' retry per-file, come rete di sicurezza ulteriore.
RUN echo 'Acquire::ForceIPv4 "true";' > /etc/apt/apt.conf.d/99force-ipv4 \
    && echo 'Acquire::http::No-Cache "true";' > /etc/apt/apt.conf.d/no-cache \
    && echo 'Acquire::http::Pipeline-Depth "0";' > /etc/apt/apt.conf.d/00pipeline \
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
            python3; \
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

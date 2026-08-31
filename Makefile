# Entry point del laboratorio. Tutto gira dentro il container: questi target
# sono comodita' per non dover ricordare i comandi docker compose a mano.

IMAGE := retro-cpu-lab:latest

.PHONY: build shell gui-shell clean \
        logic sap1 \
        c2asm-o0 c2asm-o2 \
        asm-x86-hello boot-hello \
        asm-6502-hello atari-run \
        compare-asm-01 \
        osdev-run

## --- ciclo di vita del container -------------------------------------------

build:
	docker compose build

shell: build
	docker compose run --rm lab

# Shell con Xvfb + VNC gia' avviati, per vedere GUI (es. atari800) senza
# X11 di rete verso l'host. Poi sul Mac: open vnc://localhost:5901
gui-shell: build
	docker compose run --rm --service-ports lab bash tools/gui-shell.sh

clean:
	docker compose down --rmi local -v 2>/dev/null || true

## --- logic gates simulator --------------------------------------------------

logic: build
	docker compose run --rm lab bash -c \
		"make -C src/logic run"

## --- CPU SAP-1 (arrivare alla necessita' dei registri, un passo alla volta) --

sap1: build
	docker compose run --rm lab bash -c \
		"make -C src/cpu-scratch-sap1 run"

## --- C -> assembly -----------------------------------------------------------

c2asm-o0: build
	docker compose run --rm lab bash -c \
		"cd c-to-asm && gcc -S -O0 -fverbose-asm example.c -o example.O0.s && cat example.O0.s"

c2asm-o2: build
	docker compose run --rm lab bash -c \
		"cd c-to-asm && gcc -S -O2 -fverbose-asm example.c -o example.O2.s && cat example.O2.s"

## --- assembly x86 (8086/8088 real mode) + boot sector -----------------------

asm-x86-hello: build
	docker compose run --rm lab bash -c \
		"cd asm/x86 && nasm -f bin hello.asm -o hello.bin && xxd hello.bin | head"

boot-hello: build
	docker compose run --rm lab bash -c \
		"cd osdev/x86-toy-os && nasm -f bin boot.asm -o boot.img && \
		 qemu-system-i386 -drive format=raw,file=boot.img -display none -serial mon:stdio -no-reboot"

## --- assembly 6502 (cc65) ----------------------------------------------------

asm-6502-hello: build
	docker compose run --rm lab bash -c \
		"cd asm/6502 && cl65 -t atari -o hello.xex hello.s"

# atari800 apre una vera finestra: serve un display. Usa `make gui-shell`
# (Xvfb + VNC dentro il container) e dentro quella shell lancia:
#   cd asm/6502 && atari800 -nobasic hello.xex
# poi sul Mac: open vnc://localhost:5901
atari-run: asm-6502-hello
	@echo "Costruito asm/6502/hello.xex."
	@echo "Per vederlo girare: 'make gui-shell', poi dentro la shell:"
	@echo "  cd asm/6502 && atari800 -nobasic hello.xex"
	@echo "e sul Mac: open vnc://localhost:5901"

## --- stesso programma su 6502 e 8086 ---------------------------------------

compare-asm-01: build
	docker compose run --rm lab bash -c \
		"make -C labs/asm-compare/01-repeated-addition run"

## --- OS-dev toy kernel --------------------------------------------------------

osdev-run: build
	docker compose run --rm lab bash -c \
		"cd osdev/x86-toy-os && nasm -f bin boot.asm -o boot.img && \
		 qemu-system-i386 -drive format=raw,file=boot.img"

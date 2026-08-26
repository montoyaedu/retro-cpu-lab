# Entry point del laboratorio. Tutto gira dentro il container: questi target
# sono comodita' per non dover ricordare i comandi docker compose a mano.

IMAGE := retro-cpu-lab:latest

.PHONY: build shell clean \
        logic \
        c2asm-o0 c2asm-o2 \
        asm-x86-hello boot-hello \
        asm-6502-hello atari-run \
        osdev-run

## --- ciclo di vita del container -------------------------------------------

build:
	docker compose build

shell: build
	docker compose run --rm lab

clean:
	docker compose down --rmi local -v 2>/dev/null || true

## --- logic gates simulator --------------------------------------------------

logic: build
	docker compose run --rm lab bash -c \
		"make -C src/logic run"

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

atari-run: asm-6502-hello
	docker compose run --rm lab bash -c \
		"cd asm/6502 && atari800 -nobasic hello.xex"

## --- OS-dev toy kernel --------------------------------------------------------

osdev-run: build
	docker compose run --rm lab bash -c \
		"cd osdev/x86-toy-os && nasm -f bin boot.asm -o boot.img && \
		 qemu-system-i386 -drive format=raw,file=boot.img"

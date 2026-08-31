CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Werror -g -O0
BUILD := build

.PHONY: all run verify-bytes clean

all: $(BUILD)/mul3x4-6502.bin $(BUILD)/mul3x4-8086.bin \
     $(BUILD)/run6502 $(BUILD)/run8086

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/mul3x4-6502.o: 6502.s | $(BUILD)
	ca65 $< -o $@

$(BUILD)/mul3x4-6502.bin: $(BUILD)/mul3x4-6502.o 6502.cfg
	ld65 -C 6502.cfg -o $@ $<

$(BUILD)/mul3x4-8086.bin: 8086.asm | $(BUILD)
	nasm -f bin $< -o $@

$(BUILD)/run6502: run6502.c ../../../src/emulators/mos6502/cpu.c \
                  ../../../src/emulators/mos6502/cpu.h | $(BUILD)
	$(CC) $(CFLAGS) run6502.c ../../../src/emulators/mos6502/cpu.c -o $@

$(BUILD)/run8086: run8086.c ../../../src/emulators/i8086/cpu.c \
                  ../../../src/emulators/i8086/cpu.h | $(BUILD)
	$(CC) $(CFLAGS) run8086.c ../../../src/emulators/i8086/cpu.c -o $@

verify-bytes: $(BUILD)/mul3x4-6502.bin $(BUILD)/mul3x4-8086.bin
	test "$$(xxd -p $(BUILD)/mul3x4-6502.bin | tr -d '\n')" = \
	     "a900a204186903cad0fa851000"
	test "$$(xxd -p $(BUILD)/mul3x4-8086.bin | tr -d '\n')" = \
	     "b000b9040004034975fba21000f4"
	@echo "Byte assemblati: OK"

run: all verify-bytes
	@echo "\n6502 — byte prodotti da ca65/ld65"
	xxd -g1 $(BUILD)/mul3x4-6502.bin
	@echo "\n8086 — byte prodotti da NASM"
	xxd -g1 $(BUILD)/mul3x4-8086.bin
	$(BUILD)/run6502 $(BUILD)/mul3x4-6502.bin
	$(BUILD)/run8086 $(BUILD)/mul3x4-8086.bin

clean:
	rm -rf $(BUILD)

#
# Created by ich on 03 June 2026
#
# Copyright (c) 2026 Thomas C. Ofner
#

ASM=nasm
QEMU=qemu-system-i386

CORE_DIR=core
SRC_DIR=$(CORE_DIR)/src
BUILD_DIR=build
BIN_DIR=$(BUILD_DIR)/bin
IMG_DIR=$(BUILD_DIR)/img

BOOT_SRC=$(SRC_DIR)/boot/boot.asm
LOADER_SRC=$(SRC_DIR)/boot/loader.asm
KERNEL_SRC=$(SRC_DIR)/kernel/kernel.asm

BOOT_BIN=$(BIN_DIR)/boot.bin
LOADER_BIN=$(BIN_DIR)/loader.bin
KERNEL_BIN=$(BIN_DIR)/kernel.bin

FLOPPY_IMG=$(IMG_DIR)/asos_a01_floppy_f12.img

.PHONY: all boot loader kernel floppy_image run clean always

all: floppy_image

boot: $(BOOT_BIN)

loader: $(LOADER_BIN)

kernel: $(KERNEL_BIN)

$(BOOT_BIN): $(BOOT_SRC) | always
	$(ASM) $< -f bin -o $@

$(LOADER_BIN): $(LOADER_SRC) | always
	$(ASM) $< -f bin -o $@

$(KERNEL_BIN): $(KERNEL_SRC) | always
	$(ASM) $< -f bin -o $@

floppy_image: $(FLOPPY_IMG)

$(FLOPPY_IMG): $(BOOT_BIN) $(LOADER_BIN) $(KERNEL_BIN) | always
	dd if=/dev/zero of=$(FLOPPY_IMG) bs=512 count=2880
	mkfs.fat -F 12 -R 8 -n "ASOS" $(FLOPPY_IMG)
	dd if=$(BOOT_BIN) of=$(FLOPPY_IMG) bs=512 count=1 conv=notrunc
	dd if=$(LOADER_BIN) of=$(FLOPPY_IMG) bs=512 seek=1 conv=notrunc
	mcopy -i $(FLOPPY_IMG) $(KERNEL_BIN) ::KERNEL.BIN

run: floppy_image
	$(QEMU) \
		-drive format=raw,file=$(FLOPPY_IMG),if=floppy \
		-boot a

always:
	mkdir -p $(BIN_DIR)
	mkdir -p $(IMG_DIR)

clean:
	rm -rf $(BUILD_DIR)

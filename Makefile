#
# Created by ich on 03 June 2026
#
# Copyright (c) 2026 Thomas C. Ofner
#

ASM=nasm
QEMU=qemu-system-i386

CORE_DIR=core
SRC_DIR=$(CORE_DIR)/src
BUILD_DIR=$(CORE_DIR)/build
BIN_DIR=$(BUILD_DIR)/bin
IMG_DIR=$(BUILD_DIR)/img

BOOTLOADER_SRC=$(SRC_DIR)/boot/boot.asm
BOOTLOADER_BIN=$(BIN_DIR)/boot.bin
FLOPPY_IMG=$(IMG_DIR)/asos_alpha_floppy.img

.PHONY: all bootloader floppy_image run clean always

all: floppy_image

bootloader: $(BOOTLOADER_BIN)

$(BOOTLOADER_BIN): $(BOOTLOADER_SRC) | always
	$(ASM) $< -f bin -o $@

floppy_image: $(FLOPPY_IMG)

$(FLOPPY_IMG): $(BOOTLOADER_BIN) | always
	dd if=/dev/zero of=$(FLOPPY_IMG) bs=512 count=2880
	mkfs.fat -F 12 -n "NBOS" $(FLOPPY_IMG)
	dd if=$(BOOTLOADER_BIN) of=$(FLOPPY_IMG) conv=notrunc

run: floppy_image
	$(QEMU) \
		-drive format=raw,file=$(FLOPPY_IMG),if=floppy \
		-boot a

always:
	mkdir -p $(BIN_DIR)
	mkdir -p $(IMG_DIR)

clean:
	rm -rf $(BUILD_DIR)

#
# Created by ich on 03 June 2026
#
# Copyright (c) 2026 Thomas C. Ofner
#

ASM?=nasm
QEMU?=qemu-system-i386
CC?=gcc
CC16?=/home/ich/opt/watcom/binl64/wcc
LD16?=/home/ich/opt/watcom/binl64/wlink

ASMFLAGS16?=-f obj
CFLAGS16?=-0 -d3 -s -ms -zl -zq

CORE_DIR=core
SRC_DIR=$(CORE_DIR)/src
BUILD_DIR=build
BIN_DIR=$(BUILD_DIR)/bin
IMG_DIR=$(BUILD_DIR)/img
OBJ_DIR=$(BUILD_DIR)/obj

BOOT_DIR=$(SRC_DIR)/boot
MAIN_DIR=$(SRC_DIR)/main
KERNEL_DIR=$(MAIN_DIR)/kernel

BOOT_SRC=$(BOOT_DIR)/boot.asm
LOADER_SRC=$(BOOT_DIR)/loader.asm

ENTRY_SRC=$(KERNEL_DIR)/entry.asm
ENTRY_OBJ=$(OBJ_DIR)/main/kernel/entry.obj

HEADER_DIRS=$(shell find $(MAIN_DIR) -type d -name header)
INCLUDE_FLAGS=$(foreach dir,$(HEADER_DIRS),-i=$(dir))

MAIN_C_SRC=$(shell find $(MAIN_DIR) -type f -name '*.c' | sort)
MAIN_ASM_SRC=$(filter-out $(ENTRY_SRC),$(shell find $(MAIN_DIR) -type f -name '*.asm' | sort))

MAIN_C_OBJ=$(patsubst $(MAIN_DIR)/%.c,$(OBJ_DIR)/main/%.obj,$(MAIN_C_SRC))
MAIN_ASM_OBJ=$(patsubst $(MAIN_DIR)/%.asm,$(OBJ_DIR)/main/%.obj,$(MAIN_ASM_SRC))

MAIN_OBJ=$(ENTRY_OBJ) $(MAIN_ASM_OBJ) $(MAIN_C_OBJ)

BOOT_BIN=$(BIN_DIR)/boot.bin
LOADER_BIN=$(BIN_DIR)/loader.bin
KERNEL_BIN=$(BIN_DIR)/kernel.bin

LINKER_SCRIPT=$(KERNEL_DIR)/linker.lnk

FLOPPY_IMG=$(IMG_DIR)/asos_a02_floppy_b16_fat12.img

.PHONY: all boot loader kernel floppy_image gui cli wtli clean dirs

all: floppy_image

boot: $(BOOT_BIN)

loader: $(LOADER_BIN)

kernel: $(KERNEL_BIN)

$(BOOT_BIN): $(BOOT_SRC) | dirs
	$(ASM) -f bin $< -o $@

$(LOADER_BIN): $(LOADER_SRC) | dirs
	$(ASM) -f bin $< -o $@

$(KERNEL_BIN): $(MAIN_OBJ) $(LINKER_SCRIPT) | dirs
	$(LD16) NAME $@ @$(LINKER_SCRIPT) FILE $(ENTRY_OBJ) FILE { $(MAIN_ASM_OBJ) $(MAIN_C_OBJ) }

$(OBJ_DIR)/main/%.obj: $(MAIN_DIR)/%.c | dirs
	mkdir -p $(dir $@)
	$(CC16) $(CFLAGS16) $(INCLUDE_FLAGS) -fo=$@ $<

$(OBJ_DIR)/main/%.obj: $(MAIN_DIR)/%.asm | dirs
	mkdir -p $(dir $@)
	$(ASM) $(ASMFLAGS16) $< -o $@

floppy_image: $(FLOPPY_IMG)

$(FLOPPY_IMG): $(BOOT_BIN) $(LOADER_BIN) $(KERNEL_BIN) | dirs
	dd if=/dev/zero of=$(FLOPPY_IMG) bs=512 count=2880
	mkfs.fat -F 12 -R 2 -n "ASOS" $(FLOPPY_IMG)
	dd if=$(BOOT_BIN) of=$(FLOPPY_IMG) bs=512 count=1 conv=notrunc
	dd if=$(LOADER_BIN) of=$(FLOPPY_IMG) bs=512 seek=1 conv=notrunc
	mcopy -i $(FLOPPY_IMG) $(KERNEL_BIN) ::KERNEL.BIN

gui: floppy_image
	$(QEMU) \
		-drive format=raw,file=$(FLOPPY_IMG),if=floppy \
		-boot a

cli: floppy_image
	$(QEMU) \
		-drive format=raw,file=$(FLOPPY_IMG),if=floppy \
		-boot a \
		-nographic -serial mon:stdio

wtli: floppy_image
	wt.exe new-tab --title "ASOS QEMU CLI" wsl.exe -d Ubuntu --cd $(CURDIR) -- \
		$(QEMU) \
		-drive format=raw,file=$(FLOPPY_IMG),if=floppy \
		-boot a \
		-nographic -serial mon:stdio

dirs:
	mkdir -p $(BIN_DIR)
	mkdir -p $(IMG_DIR)
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(BUILD_DIR)

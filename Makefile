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
CFLAGS16?=-0 -d3 -s -ms -zl -zq -za99 -fi=core/include/misc/types.h

CORE_DIR=core
BUILD_DIR=build
BIN_DIR=$(BUILD_DIR)/bin
IMG_DIR=$(BUILD_DIR)/img
OBJ_DIR=$(BUILD_DIR)/obj

BOOT_DIR=$(CORE_DIR)/src/boot
KERNEL_DIR=$(CORE_DIR)/src/kernel
KERNEL_MAIN_DIR=$(CORE_DIR)/src/main
ARCH_DIR=$(CORE_DIR)/src/arch
LIBC_DIR=$(CORE_DIR)/libc
CFG_DIR=$(CORE_DIR)/src/sys/cfg
SYS_DIR=$(CORE_DIR)/sys
INCLUDE_DIR=$(CORE_DIR)/include

BOOT_SRC=$(BOOT_DIR)/boot.asm
LOADER_SRC=$(BOOT_DIR)/loader.asm

ENTRY_SRC=$(KERNEL_DIR)/entry.asm
ENTRY_OBJ=$(OBJ_DIR)/core/src/kernel/entry.obj

INCLUDE_FLAGS=-i=$(INCLUDE_DIR)

KERNEL_SRC_DIRS=$(wildcard $(LIBC_DIR) $(ARCH_DIR) $(KERNEL_DIR) $(KERNEL_MAIN_DIR) $(SYS_DIR))

KERNEL_C_SRC=$(shell find $(KERNEL_SRC_DIRS) -type f -name '*.c' | sort)
KERNEL_ASM_SRC=$(filter-out $(ENTRY_SRC),$(shell find $(KERNEL_SRC_DIRS) -type f -name '*.asm' | sort))

KERNEL_C_OBJ=$(patsubst $(CORE_DIR)/%.c,$(OBJ_DIR)/core/%.obj,$(KERNEL_C_SRC))
KERNEL_ASM_OBJ=$(patsubst $(CORE_DIR)/%.asm,$(OBJ_DIR)/core/%.obj,$(KERNEL_ASM_SRC))

KERNEL_OBJ=$(ENTRY_OBJ) $(KERNEL_ASM_OBJ) $(KERNEL_C_OBJ)

BOOT_BIN=$(BIN_DIR)/boot.bin
LOADER_BIN=$(BIN_DIR)/loader.bin
KERNEL_BIN=$(BIN_DIR)/kernel.bin

LINKER_SCRIPT=$(KERNEL_DIR)/linker.lnk

SYSCONFG=$(CFG_DIR)/sysconfg.cfg
SYSCONFG_IMG=$(BIN_DIR)/sysconfg.cfg
SYSCONFG_RESERVED_SECTORS=7
SYSCONFG_RESERVED_BYTES=$(shell expr $(SYSCONFG_RESERVED_SECTORS) \* 512)

FLOPPY_IMG=$(IMG_DIR)/asos_a02_floppy_b16_fat12.img

.PHONY: all boot loader kernel floppy_image gui cli win clean dirs

all: floppy_image

boot: $(BOOT_BIN)

loader: $(LOADER_BIN)

kernel: $(KERNEL_BIN)

$(BOOT_BIN): $(BOOT_SRC) | dirs
	$(ASM) -f bin $< -o $@
	test $$(wc -c < $@) -eq 512

$(LOADER_BIN): $(LOADER_SRC) | dirs
	$(ASM) -f bin $< -o $@
	test $$(wc -c < $@) -le 512

$(KERNEL_BIN): $(KERNEL_OBJ) $(LINKER_SCRIPT) | dirs
	$(LD16) NAME $@ @$(LINKER_SCRIPT) FILE $(ENTRY_OBJ) FILE { $(KERNEL_ASM_OBJ) $(KERNEL_C_OBJ) }

$(SYSCONFG_IMG): $(SYSCONFG) | dirs
	test $$(wc -c < $<) -le $(SYSCONFG_RESERVED_BYTES)
	cp $< $@
	truncate -s $(SYSCONFG_RESERVED_BYTES) $@

$(OBJ_DIR)/core/%.obj: $(CORE_DIR)/%.c | dirs
	mkdir -p $(dir $@)
	$(CC16) $(CFLAGS16) $(INCLUDE_FLAGS) -fo=$@ $<

$(OBJ_DIR)/core/%.obj: $(CORE_DIR)/%.asm | dirs
	mkdir -p $(dir $@)
	$(ASM) $(ASMFLAGS16) $< -o $@

floppy_image: $(FLOPPY_IMG)

$(FLOPPY_IMG): $(BOOT_BIN) $(LOADER_BIN) $(SYSCONFG_IMG) $(KERNEL_BIN) | dirs
	dd if=/dev/zero of=$(FLOPPY_IMG) bs=512 count=2880
	mkfs.fat -F 12 -S 512 -s 1 -r 224 -R 2 -n "ASOS" $(FLOPPY_IMG)
	dd if=$(BOOT_BIN) of=$(FLOPPY_IMG) bs=512 count=1 conv=notrunc
	dd if=$(LOADER_BIN) of=$(FLOPPY_IMG) bs=512 seek=1 conv=notrunc
	mcopy -i $(FLOPPY_IMG) $(SYSCONFG_IMG) ::SYSCONFG.CFG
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

win: floppy_image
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

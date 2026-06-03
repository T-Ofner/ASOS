ASM=nasm

SRC_DIR=src
BUILD_DIR=build

$(BUILD_DIR)/main.bin: $(SRC_DIR)/main.asm
	$(ASM) $(SRC_DIR)/main.asm -f bin -o $(BUILD_DIR)/main.bin

.PHONY: all clean run iso run-iso
all: $(BUILD_DIR)/main.bin

run: $(BUILD_DIR)/main.bin
	qemu-system-i386 -drive format=raw,file=$(BUILD_DIR)/main.bin

run-iso: $(BUILD_DIR)/main.iso
	qemu-system-i386 -cdrom $(BUILD_DIR)/main.iso

clean:
	rm -rf $(BUILD_DIR)/*.bin $(BUILD_DIR)/*.iso $(BUILD_DIR)/iso

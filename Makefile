# Tools
CC      := clang
AS      := nasm
LD      := ld

# Files
TARGET  := kernel
BUILD_DIR := build
SRC_C   := $(filter-out arena_alloc.c, $(wildcard *.c))
SRC_S   := $(wildcard *.s)

OBJECTS := $(addprefix $(BUILD_DIR)/, $(SRC_C:.c=.o) $(SRC_S:.s=.o))

# Flags
CFLAGS  := -m32 -ffreestanding -Wall -Wextra -Werror -O2 -c -Iinclude
ASFLAGS := -f elf32
LDFLAGS := -T link.ld -m elf_i386

# Output paths
ISO_DIR := iso
BOOT_DIR := $(ISO_DIR)/boot
KERNEL := $(BOOT_DIR)/kernel.elf32
ISO := acorn.iso

.PHONY: all clean run

all: $(ISO)

$(ISO): $(KERNEL)
	grub-mkrescue -o $(ISO) $(ISO_DIR)

$(KERNEL): $(OBJECTS) link.ld
	mkdir -p $(BOOT_DIR)
	$(LD) $(LDFLAGS) $(OBJECTS) -o $(KERNEL)

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/%.o: %.s
	mkdir -p $(BUILD_DIR)
	$(AS) $(ASFLAGS) $< -o $@

run: $(ISO)
	./run.sh

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(ISO)
	rm -f $(KERNEL)

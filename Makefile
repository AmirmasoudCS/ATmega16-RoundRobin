
# Microcontroller configuration
MCU = atmega16
F_CPU = 8000000UL

# Compiler and utilities
CC = avr-gcc
OBJCOPY = avr-objcopy

# Compiler flags
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=gnu11

# Directories
SRC_DIR = src
BUILD_DIR = build

# Source files
C_SOURCES = $(wildcard $(SRC_DIR)/*.c) \
            $(wildcard $(SRC_DIR)/kernel/*.c) \
            $(wildcard $(SRC_DIR)/policies/*.c) \
            $(wildcard $(SRC_DIR)/hardware/*.c) \
            $(wildcard $(SRC_DIR)/tasks/*.c)

ASM_SOURCES = $(wildcard $(SRC_DIR)/hardware/*.S)

OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(C_SOURCES)) \
          $(patsubst $(SRC_DIR)/%.S,$(BUILD_DIR)/%.o,$(ASM_SOURCES))

# Output files
ELF = $(BUILD_DIR)/main.elf
HEX = $(BUILD_DIR)/main.hex

# Default target
all: $(HEX)

# Generate HEX file
$(HEX): $(ELF)
	$(OBJCOPY) -O ihex -R .eeprom $< $@

# Link object files
$(ELF): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@

# Compile C files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Assemble AVR assembly files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.S
	mkdir -p $(dir $@)
	$(CC) -mmcu=$(MCU) -c $< -o $@

# Clean generated files
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean

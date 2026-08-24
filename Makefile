CC = gcc
CFLAGS = -Wall -ansi -pedantic -Iheaders

BUILD_DIR = build
TARGET = $(BUILD_DIR)/assembler

SRC = main.c src/preproccessor.c src/proccessor.c src/dynamic_string.c src/error_handle.c src/check_inputs.c src/file_handeling.c src/program_data.c src/symbol_table.c
OBJ = $(SRC:%.c=$(BUILD_DIR)/%.o)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: clean
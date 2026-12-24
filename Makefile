
# Linux System Programming - Build Configuration

CC = gcc
CFLAGS = -Wall -Wextra
BIN_DIR = bin

# File operation utilities
FILE_TARGETS = $(BIN_DIR)/my_cat \
               $(BIN_DIR)/my_cp \
               $(BIN_DIR)/my_head \
               $(BIN_DIR)/my_tail \
               $(BIN_DIR)/wc

# Networking programs
NET_TARGETS = $(BIN_DIR)/client \
              $(BIN_DIR)/server

# Advanced system programming
ADV_TARGETS = $(BIN_DIR)/bmp_display

TARGETS = $(FILE_TARGETS) $(NET_TARGETS) $(ADV_TARGETS)

.PHONY: all clean

# Build all programs
all: $(TARGETS)

# Create output directory
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# Build file operation utilities
$(FILE_TARGETS): $(BIN_DIR)/%: file_operations/%.c | $(BIN_DIR)
	$(CC) $(CFLAGS) $< -o $@

# Build networking programs
$(NET_TARGETS): $(BIN_DIR)/%: networking/%.c | $(BIN_DIR)
	$(CC) $(CFLAGS) $< -o $@ -pthread

# Build framebuffer program
$(ADV_TARGETS): $(BIN_DIR)/%: advanced/%.c | $(BIN_DIR)
	$(CC) $(CFLAGS) $< -o $@

# Remove compiled binaries
clean:
	rm -f $(TARGETS)

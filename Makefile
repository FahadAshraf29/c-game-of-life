CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -O2
INCLUDES := -Iinclude

BIN_DIR := bin
BUILD_DIR := build

TABLE_OBJS := $(BUILD_DIR)/int_table.o
LIFE_OBJS  := $(BUILD_DIR)/game_of_life.o

.PHONY: all clean dirs

all: dirs $(BIN_DIR)/table_demo $(BIN_DIR)/life

dirs:
	@mkdir -p $(BIN_DIR) $(BUILD_DIR)

$(BUILD_DIR)/int_table.o: src/int_table.c include/int_table.h | dirs
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/game_of_life.o: src/game_of_life.c | dirs
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BIN_DIR)/table_demo: examples/int_table_demo.c $(TABLE_OBJS) | dirs
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@

$(BIN_DIR)/life: $(LIFE_OBJS) | dirs
	$(CC) $(CFLAGS) $(INCLUDES) $^ -o $@

clean:
	@rm -rf $(BIN_DIR) $(BUILD_DIR)

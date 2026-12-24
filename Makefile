CC = gcc
CFLAGS = -Wall -Wextra -g -Isrc -Ibuild
FLEX = flex
BISON = bison

BUILD_DIR = build
TARGET = minishell

SRCS = src/main.c src/command.c src/builtins.c src/executor.c
GEN_C = $(BUILD_DIR)/shell.tab.c $(BUILD_DIR)/lex.yy.c

all: $(TARGET)

$(BUILD_DIR)/shell.tab.c $(BUILD_DIR)/shell.tab.h: parser/shell.y
	mkdir -p $(BUILD_DIR)
	$(BISON) -d -o $(BUILD_DIR)/shell.tab.c parser/shell.y

$(BUILD_DIR)/lex.yy.c: parser/shell.l $(BUILD_DIR)/shell.tab.h
	mkdir -p $(BUILD_DIR)
	$(FLEX) -o $(BUILD_DIR)/lex.yy.c parser/shell.l

$(TARGET): $(GEN_C) $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) $(GEN_C) -o $(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all clean
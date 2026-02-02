# Makefile for System Programming Project (app1 and app2)

# Compiler and Flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -Isrc/q1 -Isrc/q2 -Isrc/common
LDFLAGS = -lm

# Executables
APP1_NAME = app1
APP2_NAME = app2

# Source directories
Q1_SRC_DIR = src/q1
Q2_SRC_DIR = src/q2
COMMON_SRC_DIR = src/common

# Output directories for objects and binaries (optional, but good practice)
OBJ_DIR = obj
BIN_DIR = .

# All source files
Q1_SRCS = $(wildcard $(Q1_SRC_DIR)/*.c)
Q2_SRCS = $(wildcard $(Q2_SRC_DIR)/*.c)
COMMON_SRCS = $(wildcard $(COMMON_SRC_DIR)/*.c)

# All object files
Q1_OBJS = $(patsubst $(Q1_SRC_DIR)/%.c, $(OBJ_DIR)/q1/%.o, $(Q1_SRCS))
Q2_OBJS = $(patsubst $(Q2_SRC_DIR)/%.c, $(OBJ_DIR)/q2/%.o, $(Q2_SRCS))
COMMON_OBJS = $(patsubst $(COMMON_SRC_DIR)/%.c, $(OBJ_DIR)/common/%.o, $(COMMON_SRCS))

ALL_OBJS = $(Q1_OBJS) $(Q2_OBJS) $(COMMON_OBJS)

# Target: all (builds both executables)
all: $(APP1_NAME) $(APP2_NAME)

# Rule to create object directories
$(OBJ_DIR)/q1/%.o: $(Q1_SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)/q1
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/q2/%.o: $(Q2_SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)/q2
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/common/%.o: $(COMMON_SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)/common
	$(CC) $(CFLAGS) -c $< -o $@


# Target: app1
$(APP1_NAME): $(Q1_OBJS) $(COMMON_OBJS)
	$(CC) $(CFLAGS) $(Q1_OBJS) $(COMMON_OBJS) -o $(BIN_DIR)/$(APP1_NAME) $(LDFLAGS)

# Target: app2
$(APP2_NAME): $(Q2_OBJS) $(COMMON_OBJS)
	$(CC) $(CFLAGS) $(Q2_OBJS) $(COMMON_OBJS) -o $(BIN_DIR)/$(APP2_NAME) $(LDFLAGS)

# Target: clean
clean:
	rm -f $(BIN_DIR)/$(APP1_NAME) $(BIN_DIR)/$(APP2_NAME)
	rm -rf $(OBJ_DIR)

.PHONY: all clean

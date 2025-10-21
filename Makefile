# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -Iinclude

# Directories
SRC_DIR = src
INC_DIR = include
TEST_DIR = tests
BENCH_DIR = benchmarks
EXAMPLE_DIR = examples
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
BIN_DIR = $(BUILD_DIR)/bin
LIB_DIR = $(BUILD_DIR)/lib

# Source files
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

# Test files
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)
TEST_BINS = $(patsubst $(TEST_DIR)/%.c,$(BIN_DIR)/%,$(TEST_SRCS))

# Benchmark files
BENCH_SRCS = $(wildcard $(BENCH_DIR)/*.c)
BENCH_BINS = $(patsubst $(BENCH_DIR)/%.c,$(BIN_DIR)/%,$(BENCH_SRCS))

# Example files
EXAMPLE_SRCS = $(wildcard $(EXAMPLE_DIR)/*.c)
EXAMPLE_BINS = $(patsubst $(EXAMPLE_DIR)/%.c,$(BIN_DIR)/%,$(EXAMPLE_SRCS))

# Library
LIB_NAME = libmyers.a
LIB_PATH = $(LIB_DIR)/$(LIB_NAME)

# Targets
.PHONY: all clean test benchmark examples help dirs

# Default target
all: dirs $(LIB_PATH) examples

# Create necessary directories
dirs:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR) $(LIB_DIR)

# Build static library
$(LIB_PATH): $(OBJS)
	@echo "Creating library $@"
	ar rcs $@ $^

# Compile source files to object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "Compiling $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Build tests
test: dirs $(LIB_PATH) $(TEST_BINS)
	@echo "Running tests..."
	@for test in $(TEST_BINS); do \
		echo "Running $$test..."; \
		./$$test || exit 1; \
	done

$(BIN_DIR)/test_%: $(TEST_DIR)/test_%.c $(LIB_PATH)
	@echo "Building test $@"
	$(CC) $(CFLAGS) $< -L$(LIB_DIR) -lmyers -o $@

# Build benchmarks
benchmark: dirs $(LIB_PATH) $(BENCH_BINS)

$(BIN_DIR)/benchmark%: $(BENCH_DIR)/benchmark%.c $(LIB_PATH)
	@echo "Building benchmark $@"
	$(CC) $(CFLAGS) $< -L$(LIB_DIR) -lmyers -o $@

# Build examples
examples: dirs $(LIB_PATH) $(EXAMPLE_BINS)

$(BIN_DIR)/%: $(EXAMPLE_DIR)/%.c $(LIB_PATH)
	@echo "Building example $@"
	$(CC) $(CFLAGS) $< -L$(LIB_DIR) -lmyers -o $@


# Run benchmarks
run-benchmark: benchmark
	@echo "Running benchmarks..."
	@for bench in $(BENCH_BINS); do \
		echo "Running $$bench..."; \
		./$$bench; \
	done

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -rf $(BUILD_DIR)

# Install (optional - installs to /usr/local by default)
PREFIX ?= /usr/local
install: $(LIB_PATH)
	@echo "Installing to $(PREFIX)..."
	install -d $(PREFIX)/lib
	install -m 644 $(LIB_PATH) $(PREFIX)/lib
	install -d $(PREFIX)/include
	install -m 644 $(INC_DIR)/*.h $(PREFIX)/include

# Uninstall
uninstall:
	@echo "Uninstalling from $(PREFIX)..."
	rm -f $(PREFIX)/lib/$(LIB_NAME)
	rm -f $(PREFIX)/include/myers.h

# Help target
help:
	@echo "Myers Bit-Parallel String Matching - Makefile targets:"
	@echo "  make          - Build library and examples"
	@echo "  make test     - Build and run tests"
	@echo "  make benchmark - Build benchmarks"
	@echo "  make examples - Build example programs"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make install  - Install library and headers"
	@echo "  make uninstall - Remove installed files"
	@echo "  make help     - Show this help message"

# Show variables (useful for debugging Makefile)
print-%:
	@echo $* = $($*)
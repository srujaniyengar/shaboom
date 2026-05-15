CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -O2 -I./include
CFLAGS_DEBUG = -Wall -Wextra -Werror -std=c99 -g -O0 -fsanitize=address -I./include

SRC_DIR = src
INC_DIR = include
TEST_DIR = tests
BUILD_DIR = build

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
TEST_SRCS = $(wildcard $(TEST_DIR)/*_test.c)
TEST_BINS = $(TEST_SRCS:$(TEST_DIR)/%_test.c=$(BUILD_DIR)/%_test)

TARGET = $(BUILD_DIR)/shaboom

.PHONY: all clean test debug help

all: $(TARGET)

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

test: CFLAGS = $(CFLAGS_DEBUG)
test: $(TEST_BINS)
	@echo "Running tests..."
	@for test in $(TEST_BINS); do \
		echo "$$test"; \
		$$test || exit 1; \
	done
	@echo "All tests passed!"

$(BUILD_DIR)/%_test: $(TEST_DIR)/%_test.c $(filter-out $(BUILD_DIR)/main.o,$(OBJS)) | $(BUILD_DIR)
	$(CC) $(CFLAGS_DEBUG) $^ -o $@

debug: CFLAGS = $(CFLAGS_DEBUG)
debug: clean $(TARGET)
	@echo "Debug build complete: $(TARGET)"

clean:
	@rm -rf $(BUILD_DIR)
	@echo "Cleaned build artifacts"

help:
	@echo "shaboom - Lightweight Linux CLI tool"
	@echo ""
	@echo "Available targets:"
	@echo "  all     Build the shaboom binary (default)"
	@echo "  test    Build and run all unit tests with sanitizers"
	@echo "  debug   Build debug binary with address sanitizer"
	@echo "  clean   Remove build artifacts"
	@echo "  help    Show this help message"
	@echo ""
	@echo "Usage: make [target]"

CC := clang

CPPFLAGS := -Isrc

CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -g -O0

BUILD_DIR := build

MAYUC := $(BUILD_DIR)/mayuc
TEST_RUNNER := $(BUILD_DIR)/mayu_tests

MAYU_SOURCES := $(wildcard src/*.c)
MAYU_HEADERS := $(wildcard src/*.h)

TEST_SOURCES := $(wildcard tests/*.c)
LIB_SOURCES := $(filter-out src/main.c,$(MAYU_SOURCES))

.PHONY: all run test integration-test clean

all: $(MAYUC)

$(MAYUC): $(MAYU_SOURCES) $(MAYU_HEADERS) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(MAYU_SOURCES) -o $@

$(TEST_RUNNER): $(TEST_SOURCES) $(LIB_SOURCES) $(MAYU_HEADERS) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TEST_SOURCES) $(LIB_SOURCES) -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

SOURCE ?= examples/first.mayu

run: all
	./$(MAYUC) $(SOURCE)

test: $(TEST_RUNNER) all
	./$(TEST_RUNNER)
	./tests/integration_test.sh ./$(MAYUC)

integration-test: all
	./tests/integration_test.sh ./$(MAYUC)

clean:
	rm -rf $(BUILD_DIR)
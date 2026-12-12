# Windows note: mingw32-make runs recipes through MSYS2's sh, so `rm` is available
# there too. Keep C:\msys64\usr\bin on PATH (sh.exe lives there).

SOURCE_DIR = src
TEST_DIR = tests/chasm
SOURCES = $(wildcard $(SOURCE_DIR)/*.c)
HEADERS = $(wildcard $(SOURCE_DIR)/*.h)
USE_WERROR = 1

# Test files
# Token tests
TEST_TOKENS_SOURCE = src/tests/test_tokens.c

ifeq ($(OS),Windows_NT)
    EXE_EXT = .exe
    # MSYS2 UCRT64 gcc ships no libasan (link fails with: cannot find -lasan),
    # so there are no sanitizers on Windows. Run `make debug` under WSL for those.
    SAN_FLAGS =
else
    EXE_EXT =
    UNAME_S := $(shell uname -s)
    ifeq ($(UNAME_S),Darwin)
        SAN_FLAGS = -fsanitize=address -fsanitize=undefined
    else
        SAN_FLAGS = -fsanitize=address -fsanitize=undefined -fsanitize=leak
    endif
endif

RM = rm -f

CC = gcc
CFLAGS = -Wall -Wextra -std=c11
CFLAGS_STRICT = -Wshadow -Wformat=2 -Wundef
ifeq ($(USE_WERROR),1)
	CFLAGS_STRICT += -Werror
endif
CFLAGS_RELEASE = -O2
CFLAGS_DEBUG = $(CFLAGS_STRICT) -O0 -ggdb $(SAN_FLAGS)

EXECUTABLE_NAME = cmc$(EXE_EXT)

# Test file exes
TEST_TOKEN_EXE = test_tokens$(EXE_EXT)

TEST_FILES = $(wildcard $(TEST_DIR)/*.cm)

.PHONY: check debug release compile_headers compile-lexer_h clean clean-gch clean-exe test test-tokens

# Default goal: syntax-check everything. Switch to `debug` once main.c exists.
check: compile_headers
	@echo ""
	@echo "--------------------------------"
	@echo "Checking syntax for:"
	@echo "$(SOURCES)"
	@echo "--------------------------------"
	$(CC) $(CFLAGS) $(CFLAGS_STRICT) -fsyntax-only $(SOURCES)
	@echo "Syntax check completed"
	@echo ""

debug: $(SOURCES) $(HEADERS)
	@echo ""
	@echo "--------------------------------"
	@echo "Compiling executable (debug)"
	@echo "--------------------------------"
	@echo ""
	$(CC) $(CFLAGS) $(CFLAGS_DEBUG) $(SOURCES) -o $(EXECUTABLE_NAME)

release: $(SOURCES) $(HEADERS)
	@echo ""
	@echo "--------------------------------"
	@echo "Compiling executable (release)"
	@echo "--------------------------------"
	@echo ""
	$(CC) $(CFLAGS) $(CFLAGS_RELEASE) $(SOURCES) -o $(EXECUTABLE_NAME)

compile_headers: compile-lexer_h

compile-lexer_h: $(HEADERS)
	@echo ""
	@echo "--------------------------------"
	@echo "Checking syntax for:" 
	@echo "$(HEADERS)"
	@echo "--------------------------------"
	$(CC) $(CFLAGS) $(CFLAGS_STRICT) -fsyntax-only $(HEADERS)
	@echo ""

clean: clean-gch clean-exe

clean-gch:
	@echo ""
	@echo "Cleaning .gch files..."
	$(RM) $(SOURCE_DIR)/*.gch
	@echo "All .gch files deleted"
	@echo ""

clean-exe:
	@echo ""
	@echo "Cleaning executables..."
	$(RM) cmc cmc.exe test_tokens test_tokens.exe
	@echo "All executables deleted"
	@echo ""

test: test-tokens

test-tokens: release
	@echo ""
	@echo "========= TESTING TOKEN OUTPUT ========="
	$(CC) $(CFLAGS) $(CFLAGS_STRICT) $(TEST_TOKENS_SOURCE) -o $(TEST_TOKEN_EXE)
	@$(TEST_TOKEN_EXE) $(EXECUTABLE_NAME) $(TEST_FILES)
	@echo "========================================"
	@echo ""
CC = gcc
CFLAGS = -std=c89 -Wall -Wextra -pedantic -I./include
LDFLAGS =

# Directories
SRCDIR = src
OBJDIR = obj
BINDIR = bin
LIBDIR = lib
TESTDIR = tests
INCDIR = include

# Source files
LIB_SOURCES = $(SRCDIR)/ansi.c
LIB_OBJECTS = $(LIB_SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
TOOL_SOURCES = $(SRCDIR)/ansi_parser.c
TOOL_OBJECTS = $(TOOL_SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
TEST_SOURCES = $(wildcard $(TESTDIR)/*.c)
TEST_OBJECTS = $(TEST_SOURCES:$(TESTDIR)/%.c=$(OBJDIR)/%.o)

# Target library, test executable, and tool
LIBRARY = $(LIBDIR)/libansi.a
TEST_TARGET = $(BINDIR)/test_ansi
TOOL_TARGET = $(BINDIR)/ansi_parser

# Default target
all: $(LIBRARY) $(TEST_TARGET) $(TOOL_TARGET)

# Create directories if they don't exist
$(OBJDIR):
	mkdir -p $(OBJDIR)

$(BINDIR):
	mkdir -p $(BINDIR)

$(LIBDIR):
	mkdir -p $(LIBDIR)

# Build the static library
$(LIBRARY): $(LIB_OBJECTS) | $(LIBDIR)
	ar rcs $(LIBRARY) $(LIB_OBJECTS)

# Build the test executable
$(TEST_TARGET): $(TEST_OBJECTS) $(LIBRARY) | $(BINDIR)
	$(CC) $(TEST_OBJECTS) $(LIBRARY) -o $(TEST_TARGET) $(LDFLAGS)

# Build the ansi_parser tool
$(TOOL_TARGET): $(TOOL_OBJECTS) $(LIBRARY) | $(BINDIR)
	$(CC) $(TOOL_OBJECTS) $(LIBRARY) -o $(TOOL_TARGET) $(LDFLAGS)

# Compile source files to object files
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile test files to object files
$(OBJDIR)/%.o: $(TESTDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -rf $(OBJDIR) $(BINDIR) $(LIBDIR)

# Run tests
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Debug build
debug: CFLAGS += -g -DDEBUG
debug: all

# Release build
release: CFLAGS += -O2 -DNDEBUG
release: all

# Check for memory leaks with valgrind
valgrind: $(TEST_TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TEST_TARGET)

# Help target
help:
	@echo "Available targets:"
	@echo "  all       - Build the library, tests, and tools (default)"
	@echo "  test      - Build and run tests"
	@echo "  clean     - Remove build artifacts"
	@echo "  debug     - Build with debug symbols"
	@echo "  release   - Build optimized release version"
	@echo "  valgrind  - Run tests with valgrind memory checker"
	@echo "  help      - Show this help message"

.PHONY: all clean test debug release valgrind help

# Makefile for Bank Accounts Transfer Program
# Alternative to CMake for simple compilation

# Compiler settings
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -pthread
LDFLAGS = -pthread

# Target settings
TARGET = bank_transfer
SOURCES = main.c input_processing.c
HEADERS = input_processing.h
TARGET_EXE = $(TARGET).exe

# Debug and release flags
DEBUG_FLAGS = -g -O0 -DDEBUG
RELEASE_FLAGS = -O3 -DNDEBUG

# Default target
all: $(TARGET_EXE)

# Build target
$(TARGET_EXE): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(RELEASE_FLAGS) -o $(TARGET_EXE) $(SOURCES) $(LDFLAGS)

# Debug build
debug: $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -o $(TARGET)_debug.exe $(SOURCES) $(LDFLAGS)

# Clean build artifacts
clean:
	if exist $(TARGET).exe del $(TARGET).exe
	if exist $(TARGET)_debug.exe del $(TARGET)_debug.exe
	if exist *.o del *.o
	@echo Build artifacts cleaned

# Format code (if clang-format is available)
format:
	@if command -v clang-format >/dev/null 2>&1; then \
		clang-format -i -style=file *.c *.h; \
		echo "Code formatted successfully"; \
	else \
		echo "clang-format not found. Install it to use this target."; \
	fi

# Generate documentation (if doxygen is available)
doc:
	@if command -v doxygen >/dev/null 2>&1; then \
		doxygen Doxyfile; \
		echo "Documentation generated successfully"; \
	else \
		echo "doxygen not found. Install it to use this target."; \
	fi

# Install target
install: $(TARGET_EXE)
	@if not exist "%USERPROFILE%\bin" mkdir "%USERPROFILE%\bin"
	copy $(TARGET_EXE) "%USERPROFILE%\bin\"
	@echo Installed $(TARGET_EXE) to %USERPROFILE%\bin\

# Uninstall target
uninstall:
	if exist "%USERPROFILE%\bin\$(TARGET_EXE)" del "%USERPROFILE%\bin\$(TARGET_EXE)"
	@echo Uninstalled $(TARGET_EXE) from %USERPROFILE%\bin\

# Help target
help:
	@echo "Available targets:"
	@echo "  all      - Build the program (default)"
	@echo "  debug    - Build with debug symbols"
	@echo "  clean    - Remove build artifacts"
	@echo "  format   - Format code with clang-format"
	@echo "  doc      - Generate documentation with doxygen"
	@echo "  install  - Install to ~/bin/"
	@echo "  uninstall- Remove from ~/bin/"
	@echo "  run      - Run the program"
	@echo "  test     - Run comprehensive test suite"
	@echo "  help     - Show this help message"

# Run target for testing
run: $(TARGET_EXE)
	.\$(TARGET_EXE)

# Test target - runs comprehensive test suite
test: $(TARGET_EXE)
	@cmd /c run_tests.bat

# Valgrind memory check (Linux only)
valgrind: debug
	@echo "Valgrind is not available on Windows. Use Visual Studio Diagnostic Tools instead."

.PHONY: all debug clean format doc install uninstall help run test valgrind

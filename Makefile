# Makefile for Grocery Store Inventory Management System

# Compiler and flags
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -O2
TARGET = grocery_inventory
SOURCE = grocery_inventory.c

# Default target
all: $(TARGET)

# Compile the program
$(TARGET): $(SOURCE)
	@echo "🔨 Compiling $(SOURCE)..."
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)
	@echo "✅ Compilation successful! Executable: $(TARGET)"

# Run the program
run: $(TARGET)
	@echo "🚀 Running $(TARGET)..."
	./$(TARGET)

# Clean compiled files and data files
clean:
	@echo "🧹 Cleaning up..."
	rm -f $(TARGET) inventory.txt sales.txt
	@echo "✅ Cleanup complete!"

# Clean only executable (keep data files)
clean-exe:
	@echo "🧹 Removing executable..."
	rm -f $(TARGET)
	@echo "✅ Executable removed!"

# Compile with debug symbols
debug: CFLAGS += -g -DDEBUG
debug: clean $(TARGET)
	@echo "🐛 Debug build complete!"

# Check for memory leaks (requires valgrind)
memcheck: $(TARGET)
	@echo "🔍 Running memory leak check..."
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

# Help message
help:
	@echo "📋 Available targets:"
	@echo "  make          - Compile the program"
	@echo "  make run      - Compile and run the program"
	@echo "  make clean    - Remove executable and data files"
	@echo "  make clean-exe- Remove only executable"
	@echo "  make debug    - Compile with debug symbols"
	@echo "  make memcheck - Run valgrind memory check"
	@echo "  make help     - Show this help message"

.PHONY: all run clean clean-exe debug memcheck help

# Basic Makefile for PlainsView Hospital Backend

CC = gcc
# Common flags: -Wall (all warnings), -g (debug symbols)
# -I flags specify include directories
# -L flags specify library directories
# -l flags specify libraries to link (e.g., -lpq for PostgreSQL)

# Add PostgreSQL include path. This might vary based on system.
# On Debian/Ubuntu: /usr/include/postgresql
# On macOS (Homebrew): /usr/local/opt/libpq/include or similar
# For the sandbox, we'll assume a standard path that `pkg-config` would find or a common one.
# We will install libpq-dev in the sandbox.
CFLAGS = -Wall -g -I$(SRCDIR) -I$(SRCDIR)/core -I$(SRCDIR)/db -I$(SRCDIR)/models -I$(SRCDIR)/api $(shell pkg-config --cflags libpq)
LDFLAGS = $(shell pkg-config --libs libpq) # -lcivetweb # Example, will be added when libs are integrated

# Source directory
SRCDIR = src

# List all C source files
# This will find .c files in src/ and its subdirectories like src/core/, src/db/, etc.
SOURCES = $(wildcard $(SRCDIR)/*.c \
           $(SRCDIR)/core/*.c \
           $(SRCDIR)/db/*.c \
           $(SRCDIR)/models/*.c \
           $(SRCDIR)/api/*.c)

# Object files directory
OBJDIR = obj

# Generate object file names from source file names
# e.g., src/main.c -> obj/main.o
# e.g., src/core/server.c -> obj/core/server.o
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))

# Executable name
TARGET = plainsview_hospital

# Default target: build the executable
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compile source files into object files
# This pattern rule handles compilation for files in SRCDIR and its subdirectories
# e.g., obj/core/server.o: src/core/server.c
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(@D) # Create subdirectory in obj if it doesn't exist (e.g., obj/core)
	$(CC) $(CFLAGS) -c -o $@ $<

# Clean build artifacts
clean:
	rm -rf $(OBJDIR) $(TARGET)

# Phony targets (targets that don't represent actual files)
.PHONY: all clean

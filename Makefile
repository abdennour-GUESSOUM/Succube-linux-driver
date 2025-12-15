CC = gcc
CFLAGS = -Wall -Wextra -g -I. -IUnity/src
LDFLAGS = -lpthread -lm

# Source files
SRC = categories.c fdtable.c pubsub.c
OBJ = $(SRC:.c=.o)

# Test files
TEST_SRC = tests/test_open.c tests/test_write.c tests/test_sequence.c tests/test_read.c tests/test_close.c tests/test_ioctl.c tests/test_main.c
TEST_OBJ = $(TEST_SRC:.c=.o)
UNITY_OBJ = Unity/src/unity.o

# Executables
MAIN_EXE = exe
TEST_EXE = test_runner

# Default target
all: $(MAIN_EXE)

# Build main executable
$(MAIN_EXE): main.o $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Build and run tests
test: $(TEST_EXE)
	./$(TEST_EXE)

# Build test executable (unifié avec open et write)
$(TEST_EXE): $(TEST_OBJ) $(OBJ) $(UNITY_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compile Unity framework
$(UNITY_OBJ): Unity/src/unity.c Unity/src/unity.h
	$(CC) $(CFLAGS) -c $< -o $@

# Generic rule for object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean
clean:
	rm -f $(MAIN_EXE) $(TEST_EXE)
	rm -f *.o tests/*.o Unity/src/*.o

.PHONY: all test clean
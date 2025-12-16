CC = gcc
CFLAGS = -Wall -Wextra -g -I. -IUnity/src
LDFLAGS = -lpthread -lm

# Fichiers sources
SRC = categories.c fdtable.c pubsub.c
OBJ = $(SRC:.c=.o)

# Fichiers de test
TEST_SRC = tests/test_open.c tests/test_write.c tests/test_sequence.c tests/test_read.c tests/test_close.c tests/test_ioctl.c tests/test_main.c
TEST_OBJ = $(TEST_SRC:.c=.o)
UNITY_OBJ = Unity/src/unity.o

# Exécutables
MAIN_EXE = exe
TEST_EXE = test_runner

# Cible par défaut
all: $(MAIN_EXE)

# Construction de l'exécutable principal
$(MAIN_EXE): main.o $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Construction et exécution des tests
test: $(TEST_EXE)
	./$(TEST_EXE)

# Construction de l'exécutable de test (unifié avec open et write)
$(TEST_EXE): $(TEST_OBJ) $(OBJ) $(UNITY_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compilation du framework Unity
$(UNITY_OBJ): Unity/src/unity.c Unity/src/unity.h
	$(CC) $(CFLAGS) -c $< -o $@

# Règle générique pour les fichiers objets
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -f $(MAIN_EXE) $(TEST_EXE)
	rm -f *.o tests/*.o Unity/src/*.o

.PHONY: all test clean
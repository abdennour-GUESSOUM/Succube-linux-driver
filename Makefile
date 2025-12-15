CC = gcc
CFLAGS = -Wall -Wextra -g -I. -IUnity/src
LDFLAGS = -lpthread -lm

# Source files
SRC = categories.c fdtable.c pubsub.c
OBJ = $(SRC:.c=.o)

# Test files
TEST_SRC = tests/test_open.c tests/test_main.c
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
	@echo "✓ Compilation réussie: $(MAIN_EXE)"

# Build and run tests
test: $(TEST_EXE)
	@echo "\n========================================="
	@echo "   Exécution des tests Unity"
	@echo "=========================================\n"
	./$(TEST_EXE)

# Build test executable
$(TEST_EXE): $(TEST_OBJ) $(OBJ) $(UNITY_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "✓ Tests compilés avec succès"

# Compile Unity framework
$(UNITY_OBJ): Unity/src/unity.c Unity/src/unity.h
	$(CC) $(CFLAGS) -c $< -o $@

# Generic rule for object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Code coverage
coverage: CFLAGS += --coverage
coverage: LDFLAGS += --coverage
coverage: clean $(TEST_EXE)
	@echo "\n========================================="
	@echo "   Tests avec couverture de code"
	@echo "=========================================\n"
	./$(TEST_EXE)
	@echo "\n--- Génération du rapport de couverture ---"
	gcov $(SRC)
	@echo "\n✓ Fichiers .gcov générés"

# Memory check with Valgrind
memcheck: $(TEST_EXE)
	@echo "\n========================================="
	@echo "   Vérification mémoire avec Valgrind"
	@echo "=========================================\n"
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TEST_EXE)

# Static analysis
analyze:
	@echo "\n========================================="
	@echo "   Analyse statique du code"
	@echo "=========================================\n"
	cppcheck --enable=all --suppress=missingIncludeSystem .

# Clean build artifacts
clean:
	rm -f $(MAIN_EXE) $(TEST_EXE)
	rm -f *.o tests/*.o Unity/src/*.o
	rm -f *.gcda *.gcno *.gcov
	rm -f coverage.info
	rm -rf coverage_html
	@echo "✓ Nettoyage terminé"

# Clean and rebuild
rebuild: clean all

# Help
help:
	@echo "Makefile pour Succube"
	@echo ""
	@echo "Cibles disponibles:"
	@echo "  make          - Compile le programme principal"
	@echo "  make test     - Compile et exécute les tests Unity"
	@echo "  make coverage - Exécute les tests avec couverture de code"
	@echo "  make memcheck - Vérifie les fuites mémoire avec Valgrind"
	@echo "  make analyze  - Analyse statique avec cppcheck"
	@echo "  make clean    - Nettoie les fichiers compilés"
	@echo "  make rebuild  - Nettoie et recompile"
	@echo "  make help     - Affiche cette aide"

.PHONY: all test coverage memcheck analyze clean rebuild help
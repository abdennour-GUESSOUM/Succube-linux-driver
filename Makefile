# ==================================================
# Compilateur et options
# ==================================================
CC      = gcc
CFLAGS  = -Wall -Wextra -g \
          -Iinclude \
          -Itests/unity

LDFLAGS = -lm

# ==================================================
# Dossiers
# ==================================================
SRC_DIR    = src
TEST_DIR   = tests
UNITY_DIR  = tests/unity
BUILD_DIR  = build

# ==================================================
# Sources de la bibliothèque
# ==================================================
LIB_SRC = \
	$(SRC_DIR)/pubsub.c \
	$(SRC_DIR)/categories.c \
	$(SRC_DIR)/fdtable.c

LIB_OBJ = $(LIB_SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# ==================================================
# Sources des tests
# ==================================================
TEST_SRC = \
	$(TEST_DIR)/test_open.c \
	$(TEST_DIR)/test_write.c \
	$(TEST_DIR)/test_read.c \
	$(TEST_DIR)/test_sequence.c \
	$(TEST_DIR)/test_close.c \
	$(TEST_DIR)/test_ioctl.c \
	$(TEST_DIR)/test_main.c

TEST_OBJ = $(TEST_SRC:$(TEST_DIR)/%.c=$(BUILD_DIR)/%.o)

# ==================================================
# Unity
# ==================================================
UNITY_OBJ = $(BUILD_DIR)/unity.o

# ==================================================
# Exécutable de test
# ==================================================
TEST_EXE = $(BUILD_DIR)/test_runner


# ==================================================
# Cible par défaut
# ==================================================
all: test example

# ==================================================
# Lancer les tests
# ==================================================
test: $(TEST_EXE)
	./$(TEST_EXE)


# ==================================================
# Link de l'exécutable de test
# ==================================================
$(TEST_EXE): $(LIB_OBJ) $(TEST_OBJ) $(UNITY_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# ==================================================
# Compilation des fichiers source
# ==================================================
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# ==================================================
# Compilation de Unity
# ==================================================
$(UNITY_OBJ): $(UNITY_DIR)/unity.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# ==================================================
# Exemple utilisateur
# ==================================================
EXAMPLE_SRC = example.c
EXAMPLE_OBJ = $(BUILD_DIR)/example.o
EXAMPLE_EXE = $(BUILD_DIR)/example

$(EXAMPLE_OBJ): $(EXAMPLE_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(EXAMPLE_EXE): $(EXAMPLE_OBJ) $(LIB_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

example: $(EXAMPLE_EXE)
	./$(EXAMPLE_EXE)

# ==================================================
# Création du dossier build
# ==================================================
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# ==================================================
# Nettoyage
# ==================================================
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all test clean

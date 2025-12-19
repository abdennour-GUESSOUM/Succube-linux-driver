# ==================================================
# Makefile V2 - Module Kernel + Tests + Example
# ==================================================

# ==================================================
# Répertoires
# ==================================================
SRC_DIR     := src
TEST_DIR    := tests
UNITY_DIR   := tests/unity
EXAMPLE_DIR := .
BUILD_DIR   := build

# ==================================================
# Kernel
# ==================================================
KDIR := /lib/modules/$(shell uname -r)/build
PWD  := $(shell pwd)

# ==================================================
# Compilation user-space
# ==================================================
CC      := gcc
CFLAGS  := -Wall -Wextra -g -I$(UNITY_DIR) -lpthread
LDFLAGS := -lm -pthread

# ==================================================
# Tests
# ==================================================
TEST_SRC := \
	$(TEST_DIR)/test_open.c \
	$(TEST_DIR)/test_write.c \
	$(TEST_DIR)/test_read.c \
	$(TEST_DIR)/test_sequence.c \
	$(TEST_DIR)/test_close.c \
	$(TEST_DIR)/test_ioctl.c \
	$(TEST_DIR)/test_main.c

TEST_OBJ  := $(TEST_SRC:$(TEST_DIR)/%.c=$(BUILD_DIR)/%.o)
UNITY_OBJ := $(BUILD_DIR)/unity.o
TEST_EXE  := $(BUILD_DIR)/test_runner

# ==================================================
# Example
# ==================================================
EXAMPLE_SRC := $(EXAMPLE_DIR)/example.c
EXAMPLE_EXE := $(BUILD_DIR)/example

# ==================================================
# Cibles
# ==================================================
.PHONY: all kernel module test example install uninstall reload clean help

# Commande par défaut
all: kernel

# ==================================================
# Module kernel
# ==================================================
kernel: module

module:
	$(MAKE) -C $(KDIR) M=$(PWD)/$(SRC_DIR) modules

# ==================================================
# Tests (tout-en-un)
# ==================================================
test: module install $(TEST_EXE)
	@echo "=========================================="
	@echo "Lancement des tests..."
	@echo "=========================================="
	./$(TEST_EXE)

$(TEST_EXE): $(TEST_OBJ) $(UNITY_OBJ)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(UNITY_OBJ): $(UNITY_DIR)/unity.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# ==================================================
# Example utilisateur
# ==================================================
example: module install $(EXAMPLE_EXE)
	@echo "=========================================="
	@echo "Lancement de l'exemple utilisateur..."
	@echo "=========================================="
	./$(EXAMPLE_EXE)

$(EXAMPLE_EXE): $(EXAMPLE_SRC) | $(BUILD_DIR)
	$(CC) -Wall -Wextra -g -o $@ $<

# ==================================================
# Build dir
# ==================================================
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# ==================================================
# Nettoyage
# ==================================================
clean: uninstall clean-module clean-test
	rm -f $(EXAMPLE_EXE)

clean-module:
	$(MAKE) -C $(KDIR) M=$(PWD)/$(SRC_DIR) clean
	rm -f $(SRC_DIR)/*.o \
	      $(SRC_DIR)/*.ko \
	      $(SRC_DIR)/*.mod.c \
	      $(SRC_DIR)/*.mod \
	      $(SRC_DIR)/*.order \
	      $(SRC_DIR)/*.symvers

clean-test:
	rm -rf $(BUILD_DIR)

# ==================================================
# Gestion du module
# ==================================================
install:
	@echo "Chargement du module..."
	sudo insmod $(SRC_DIR)/pubsub_driver.ko
	@echo "Module chargé !"
	@dmesg | tail -10

uninstall:
	@echo "Déchargement du module..."
	-sudo rmmod pubsub_driver 2>/dev/null || true
	@echo "Module déchargé !"

reload:
	$(MAKE) uninstall
	$(MAKE) clean-module
	$(MAKE) module
	$(MAKE) install

# ==================================================
# Aide
# ==================================================
help:
	@echo "=========================================="
	@echo "Commandes disponibles :"
	@echo "=========================================="
	@echo "  make / make kernel  - Compile le module kernel"
	@echo "  make example        - Compile et lance example.c"
	@echo "  make test           - Compile et exécute les tests"
	@echo "  make install        - Charge le module (sudo requis)"
	@echo "  make uninstall      - Décharge le module"
	@echo "  make reload         - Nettoie, recompile et recharge"
	@echo "  make clean          - Décharge le module et nettoie tout"
	@echo "=========================================="

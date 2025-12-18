# ==================================================
# Makefile V2 - Module Kernel + Tests User Space
# ==================================================

# ==================================================
# PARTIE 1 : Module Kernel
# ==================================================
obj-m += pubsub_driver.o

# Répertoire des sources du noyau
KDIR = /lib/modules/$(shell uname -r)/build
PWD = $(shell pwd)

# ==================================================
# PARTIE 2 : Tests en espace utilisateur
# ==================================================
CC      = gcc
CFLAGS  = -Wall -Wextra -g -I../tests/unity
LDFLAGS = -lm

TEST_DIR   = ../tests
UNITY_DIR  = ../tests/unity
BUILD_DIR  = ../build

# Sources des tests
TEST_SRC = \
	$(TEST_DIR)/test_open.c \
	$(TEST_DIR)/test_write.c \
	$(TEST_DIR)/test_read.c \
	$(TEST_DIR)/test_sequence.c \
	$(TEST_DIR)/test_close.c \
	$(TEST_DIR)/test_ioctl.c \
	$(TEST_DIR)/test_main.c \
	$(TEST_DIR)/test_fifo.c \
	$(TEST_DIR)/test_concu.c \
	$(TEST_DIR)/test_stress.c \

TEST_OBJ = $(TEST_SRC:$(TEST_DIR)/%.c=$(BUILD_DIR)/%.o)
UNITY_OBJ = $(BUILD_DIR)/unity.o
TEST_EXE = $(BUILD_DIR)/test_runner

# ==================================================
# Cibles principales
# ==================================================
.PHONY: all module test clean clean-module clean-test install uninstall logs reload help

# Par défaut : compiler le module seulement
all: module

# ==================================================
# Compilation du module kernel
# ==================================================
module:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

# ==================================================
# Compilation des tests
# ==================================================
test: $(TEST_EXE)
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

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# ==================================================
# Nettoyage
# ==================================================
clean: clean-module clean-test

clean-module:
	$(MAKE) -C $(KDIR) M=$(PWD) clean
	rm -f *.o *.ko *.mod.c *.mod *.order *.symvers

clean-test:
	rm -rf $(BUILD_DIR)

# ==================================================
# Gestion du module kernel
# ==================================================
install:
	@echo "Chargement du module..."
	sudo insmod pubsub_driver.ko
	@echo "Module chargé !"
	@dmesg | tail -10

uninstall:
	@echo "Déchargement du module..."
	-sudo rmmod pubsub_driver 2>/dev/null || true
	@echo "Module déchargé !"

logs:
	@echo "=========================================="
	@echo "Logs du module (dmesg) :"
	@echo "=========================================="
	dmesg | tail -30

reload: uninstall clean-module module install

# ==================================================
# Aide
# ==================================================
help:
	@echo "=========================================="
	@echo "Cibles disponibles :"
	@echo "=========================================="
	@echo "  make            - Compile le module kernel"
	@echo "  make module     - Compile le module kernel"
	@echo "  make test       - Compile et exécute les tests"
	@echo "  make install    - Charge le module (sudo requis)"
	@echo "  make uninstall  - Décharge le module (sudo requis)"
	@echo "  make reload     - Recompile et recharge le module"
	@echo "  make logs       - Affiche les logs kernel (dmesg)"
	@echo "  make clean      - Nettoie tout"
	@echo "=========================================="

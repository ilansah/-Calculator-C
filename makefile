# Compilateur et options
CC = gcc
CFLAGS = -Wall -Wextra -std=c99
CFLAGS_DEBUG = $(CFLAGS) -g -DDEBUG
TARGET = calculette.exe
SOURCE = calculette.c

# Fichiers de test
TESTS = test_0.txt test_1.txt test_2.txt test_3.txt

# Cible par défaut
all: $(TARGET)

# Compilation normale
$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

# Compilation en mode debug
debug: $(SOURCE)
	$(CC) $(CFLAGS_DEBUG) -o $(TARGET) $(SOURCE)

# Compilation avec optimisation
release: $(SOURCE)
	$(CC) $(CFLAGS) -O2 -o $(TARGET) $(SOURCE)

# Exécuter tous les tests
test: $(TARGET)
	@echo "=== Exécution des tests ==="
	@for test in $(TESTS); do \
		if [ -f $$test ]; then \
			echo "\n--- Test: $$test ---"; \
			./$(TARGET) $$test; \
		fi \
	done

# Exécuter un test spécifique
test_%: $(TARGET)
	@echo "=== Test $@ ==="
	./$(TARGET) $@.txt

# Nettoyage
clean:
	rm -f $(TARGET) *.o

# Nettoyage complet
distclean: clean
	rm -f *~ *.bak

# Aide
help:
	@echo "Makefile pour Calculette"
	@echo ""
	@echo "Cibles disponibles:"
	@echo "  make          - Compile le programme"
	@echo "  make debug    - Compile en mode debug"
	@echo "  make release  - Compile avec optimisations"
	@echo "  make test     - Exécute tous les tests"
	@echo "  make test_0   - Exécute test_0.txt"
	@echo "  make clean    - Supprime les fichiers compilés"
	@echo "  make help     - Affiche cette aide"

.PHONY: all debug release test clean distclean help
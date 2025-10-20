# Makefile pour Trie (Matrice et Hachage)

CC = gcc
CFLAGS = -Wall -g -std=c99

SRC = main.c trie.c table_hashage.c

M_OBJ = main_m.o trie_m.o table_hashage_m.o
H_OBJ = main_h.o trie_h.o table_hashage_h.o

all: trie_matrice.exe trie_hachage.exe

# version MATRICE
trie_matrice.exe: $(M_OBJ)
	@echo "Compile MATRICE..."
	@$(CC) $(CFLAGS) $(M_OBJ) -o $@

# version HACHAGE
trie_hachage.exe: $(H_OBJ)
	@echo "Compile HACHAGE..."
	@$(CC) $(CFLAGS) $(H_OBJ) -o $@

# compilation des objets MATRICE
%_m.o: %.c trie.h table_hashage.h
	@$(CC) $(CFLAGS) -DMATRICE -c $< -o $@

# compilation des objets HACHAGE
%_h.o: %.c trie.h table_hashage.h
	@$(CC) $(CFLAGS) -DHACHAGE -c $< -o $@

# nettoyer tout
clean:
	@echo "Suppression des objets et exe..."
	@del /Q *.o trie_matrice.exe trie_hachage.exe 2>nul || true

.PHONY: all clean

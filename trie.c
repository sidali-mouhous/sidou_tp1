#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "trie.h"
#include "table_hashage.h"

/* Création d'un trie vide */
Trie createTrie(int maxNode) {
    if (maxNode <= 0) {
        fprintf(stderr, "Erreur: maxNode doit être supérieur à 0.\n");
        exit(EXIT_FAILURE);
    }

    Trie trie = (Trie)malloc(sizeof(struct _trie));
    if (!trie) {
        fprintf(stderr, "Erreur: échec de l'allocation mémoire pour le trie.\n");
        exit(EXIT_FAILURE);
    }

    trie->maxNode = maxNode;
    trie->nextNode = 1;

#ifdef MATRICE
    trie->transition = (int **)malloc(UCHAR_MAX * sizeof(int *));
    for (int i = 0; i < UCHAR_MAX; i++) {
        trie->transition[i] = (int *)malloc(maxNode * sizeof(int));
        for (int j = 0; j < maxNode; j++)
            trie->transition[i][j] = -1;  // Indique aucune transition
    }
#else
    trie->transition = (List *)calloc(maxNode, sizeof(List));
#endif

    trie->finite = (char *)calloc(maxNode, sizeof(char));
    return trie;
}

/* Libération du trie */
void freeTrie(Trie trie) {
    if (!trie) return;

#ifdef MATRICE
    for (int i = 0; i < UCHAR_MAX; i++)
        free(trie->transition[i]);
    free(trie->transition);
#else
    for (int i = 0; i < trie->maxNode; i++) {
        List current = trie->transition[i];
        while (current) {
            List temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(trie->transition);
#endif

    free(trie->finite);
    free(trie);
}

/* Insertion d'un mot dans le trie */
void insertInTrie(Trie trie, unsigned char *w) {
    int currentState = 0;
    while (*w) {
        unsigned char letter = *w;

#ifdef MATRICE
        if (trie->transition[letter][currentState] == -1) {
            if (trie->nextNode >= trie->maxNode) {
                fprintf(stderr, "Erreur: nombre maximal de noeuds atteint.\n");
                exit(EXIT_FAILURE);
            }
            trie->transition[letter][currentState] = trie->nextNode++;
        }
        currentState = trie->transition[letter][currentState];
#else
        currentState = updateState(trie, currentState, letter);
#endif
        ++w;
    }
    trie->finite[currentState] = 1;  // Marquer l'état comme terminal
}

/* ici on verifie la présence d'un mot dans le trie */
int isInTrie(Trie trie, unsigned char *w) {
    int currentState = 0;
    while (*w) {
        unsigned char letter = *w;

#ifdef MATRICE
        if (trie->transition[letter][currentState] == -1)
            return 0;
        currentState = trie->transition[letter][currentState];
#else
        int index = fonctionDeHashage(currentState, letter, trie->maxNode);
        List temp = trie->transition[index];
        while (temp && !(temp->startNode == currentState && temp->letter == letter))
            temp = temp->next;
        if (!temp) return 0;
        currentState = temp->targetNode;
#endif
        ++w;
    }
    return trie->finite[currentState];
}

/* Insertion des préfixes d'un mot */
void insertPrefixInTrie(Trie trie, unsigned char *w) {
    size_t len = strlen((const char *)w);
    for (size_t i = 1; i <= len; ++i) {
        unsigned char tmp[i + 1];
        strncpy((char*)tmp, (char*)w, i);
        tmp[i] = '\0';
        insertInTrie(trie, tmp);
    }
}

/* Insertion des suffixes d'un mot */
void insertSuffixInTrie(Trie trie, unsigned char *w) {
    size_t len = strlen((const char *)w);
    for (size_t i = 0; i < len; ++i)
        insertInTrie(trie, w + i);
}

/* Insertion des facteurs d'un mot */
void insertFactInTrie(Trie trie, unsigned char *w) {
    size_t len = strlen((const char *)w);
    for (size_t start = 0; start < len; ++start) {
        for (size_t end = start + 1; end <= len; ++end) {
            unsigned char tmp[end - start + 1];
            strncpy((char*)tmp, (char*)(w + start), end - start);
            tmp[end - start] = '\0';
            insertInTrie(trie, tmp);
        }
    }
}

#ifndef TRIE_H
#define TRIE_H

#include "table_hashage.h"

// on doit choisir MATRICE ou HACHAGE avant de compiler
#if !defined(MATRICE) && !defined(HACHAGE)
#error "Vous devez définir soit MATRICE soit HACHAGE pour compiler ce programme."
#endif

#ifdef MATRICE
struct _trie {
    int maxNode;    // max noeuds possibles
    int nextNode;   // prochain noeud libre
    int **transition; // matrice de transitions
    char *finite;   // états terminaux
};

#elif defined(HACHAGE)
struct _trie {
    int maxNode;    
    int nextNode;   
    List *transition; // liste d'adjacence pour hachage
    char *finite;   
};
#endif

typedef struct _trie *Trie;

// fonctions principales pour créer et manipuler le trie
Trie createTrie(int maxNode);
void insertInTrie(Trie trie, unsigned char *w);
int isInTrie(Trie trie, unsigned char *w);
void insertPrefixInTrie(Trie trie, unsigned char *w);
void insertSuffixInTrie(Trie trie, unsigned char *w);
void insertFactInTrie(Trie trie, unsigned char *w);

#endif // TRIE_H

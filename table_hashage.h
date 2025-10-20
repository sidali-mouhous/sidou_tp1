#ifndef TABLE_HASHAGE_H
#define TABLE_HASHAGE_H

#include <stdlib.h>
#include <stdio.h>

struct _list {
    int startNode;
    int targetNode;
    unsigned char letter;
    struct _list *next;
};
typedef struct _list *List;

typedef struct _trie *Trie;

// fonctions pour gérer le hachage et les transitions
int fonctionDeHashage(int state, unsigned char c, int maxNode);
int updateState(Trie trie, int currentState, unsigned char letter);

#endif

#include "table_hashage.h"
#include "trie.h"  

// fonction de hachage simple pour calculer l'index
int fonctionDeHashage(int state, unsigned char c, int maxNode) {
    return (state * 31 + c) % maxNode; // ici on combine état + lettre
}

#ifdef HACHAGE
// ici on crée ou récupère une transition dans le trie
int updateState(Trie trie, int currentState, unsigned char letter) {
    int index = fonctionDeHashage(currentState, letter, trie->maxNode); // calcul de l'index

    // ici on cherche si la transition existe déjà
    List temp = trie->transition[index];
    while (temp) {
        if (temp->startNode == currentState && temp->letter == letter)
            return temp->targetNode; // trouvée, on retourne
        temp = temp->next;
    }

    // ici on crée une nouvelle transition
    List newTransition = (List)malloc(sizeof(struct _list));
    if (!newTransition) {
        fprintf(stderr, "Erreur : plus de mémoire.\n");
        exit(EXIT_FAILURE);
    }

    newTransition->startNode = currentState;
    newTransition->letter = letter;
    newTransition->targetNode = trie->nextNode++;
    newTransition->next = trie->transition[index]; 

    trie->transition[index] = newTransition; 

    return newTransition->targetNode; 
}
#endif 

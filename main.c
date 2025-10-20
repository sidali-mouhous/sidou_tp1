// main.c
#include <stdio.h>
#include "trie.h"


#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define CYAN    "\033[36m"
#define YELLOW  "\033[33m"

int main() {
    // Création d'un trie avec un maximum de 100 noeuds
    Trie trie = createTrie(100);
    unsigned char word1[] = "abcd";
    unsigned char word2[] = "aebc";
    unsigned char word3[] = "cdae";

    // ici cest l'insertion de mots dans le trie
    insertInTrie(trie, word1);
    insertInTrie(trie, word2);
    insertInTrie(trie, word3);

    // === JE TEST DES MOTS ===
    printf("\n" CYAN "=== TEST DES MOTS ===" RESET "\n");
    printf("  Mot %-6s -> %s\n", "'abcd'", isInTrie(trie, word1) ? GREEN "oui" RESET : RED "non" RESET);
    printf("  Mot %-6s -> %s\n", "'aebc'", isInTrie(trie, word2) ? GREEN "oui" RESET : RED "non" RESET);
    printf("  Mot %-6s -> %s\n", "'cdae'", isInTrie(trie, word3) ? GREEN "oui" RESET : RED "non" RESET);
    printf("  Mot %-6s -> %s\n", "'abc'",  isInTrie(trie, (unsigned char *)"abc") ? GREEN "oui" RESET : RED "non" RESET);
    printf("  Mot %-6s -> %s\n", "'cda'",  isInTrie(trie, (unsigned char *)"cda") ? GREEN "oui" RESET : RED "non" RESET);

    // === JE TEST DES PREFIXES ===
    printf("\n" CYAN "=== TEST DES PREFIXES POUR LE MOT 'abcd' ===" RESET "\n");
    insertPrefixInTrie(trie, word1);
    unsigned char *prefixes[] = { (unsigned char *)"a", (unsigned char *)"adc" };
    for (int i = 0; i < 2; i++) {
        printf("  Prefixe %-5s -> %s\n", 
            prefixes[i], 
            isInTrie(trie, prefixes[i]) ? GREEN "oui" RESET : RED "non" RESET
        );
    }

    // === JE TEST DES SUFFIXES ===
    printf("\n" CYAN "=== TEST DES SUFFIXES POUR LE MOT 'aebc' ===" RESET "\n");
    insertSuffixInTrie(trie, word2);
    unsigned char *suffixes[] = { (unsigned char *)"ebc", (unsigned char *)"ae" };
    for (int i = 0; i < 2; i++) {
        printf("  Suffixe %-5s -> %s\n", 
            suffixes[i], 
            isInTrie(trie, suffixes[i]) ? GREEN "oui" RESET : RED "non" RESET
        );
    }

    // === JE TEST DES FACTEURS ===
    printf("\n" CYAN "=== TEST DES FACTEURS  POUR LE MOT 'cdae' ===" RESET "\n");
    insertFactInTrie(trie, word3);
    unsigned char *factors[] = { (unsigned char *)"cd", (unsigned char *)"da" };
    for (int i = 0; i < 2; i++) {
        printf("  Facteur %-5s -> %s\n", 
            factors[i], 
            isInTrie(trie, factors[i]) ? GREEN "oui" RESET : RED "non" RESET
        );
    }

    printf("\n" YELLOW "Tests terminés." RESET "\n");

    return 0;
}

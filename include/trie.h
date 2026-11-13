#include <stdlib.h>

#ifndef TRIE_H
#define TRIE_H

typedef struct s_node t_node;
typedef struct s_trie t_trie;

t_trie * trie_create();
int trie_register_word(t_trie * trie, const char * word);
int trie_delete(t_trie * trie);
int trie_start(t_trie * trie, char c);
int trie_goto(t_trie * trie, char c);
int trie_get(t_trie * trie, int * out_is_word);
int trie_reset(t_trie * trie);

#endif
#include <string.h>
#include <stdio.h>

#include "trie.h"

#define ERROR 1
#define SUCCESS 0

// 26 letters + 1 for unhandle
#define CHAR_CAPACITY 27

typedef struct s_node {
    int is_word;
    struct s_node * parent;
    struct s_node * nodes[CHAR_CAPACITY];
} t_node;

typedef struct s_trie {
    t_node * roots[CHAR_CAPACITY];
    t_node * current;
} t_trie;

t_trie * trie_create();
int trie_register_word(t_trie * trie, const char * word);
int trie_delete(t_trie * trie);
int trie_start(t_trie * trie, char c);
int trie_goto(t_trie * trie, char c);
int trie_get(t_trie * trie, int * out_is_word);
int trie_reset(t_trie * trie);

// Helpers
int word_is_valid(const char * word, size_t len);
int node_delete(t_node * node);
t_node * node_create(t_node * parent);
size_t char_to_index(char c);

t_trie * trie_create(){
    t_trie * trie = malloc(sizeof(*trie));

    if(trie == NULL){
        perror("Couldn't allocate trie");
        return NULL;
    }

    memset((trie -> roots), 0, sizeof(trie -> roots));
    (trie -> current) = NULL;

    return trie;
}

int trie_register_word(t_trie * trie, const char * word){
    if(trie == NULL){
        return ERROR;
    }

    if(word == NULL){
        return ERROR;
    }

    size_t word_len = strlen(word);

    if(!word_is_valid(word, word_len)){
        return ERROR;
    }

    size_t index = char_to_index(word[0]);

    if(index == 0){
        return ERROR;
    }

    t_node * node = (trie -> roots)[index];

    if(node == NULL){
        t_node * new_node = node_create(NULL);

        if(new_node == NULL){
            return ERROR;
        }

        (trie -> roots)[index] = new_node;
        node = (trie -> roots)[index];
    }

    for(size_t i = 1; i < word_len; i++){
        index = char_to_index(word[i]);

        if(index == 0){
            return ERROR;
        }

        if((node -> nodes)[index] == NULL){
            t_node * new_node = node_create(node);

            if(new_node == NULL){
                return ERROR;
            }

            (node -> nodes)[index] = new_node;
        }

        node = (node -> nodes)[index];
    }

    (node -> is_word) = 1;

    return SUCCESS;
}

int trie_delete(t_trie * trie){
    if(trie == NULL){
        return ERROR;
    }

    for(size_t i = 0; i < CHAR_CAPACITY; i++){
        if(node_delete((trie -> roots)[i])){
            return ERROR;
        }
    }

    free(trie);

    return SUCCESS;
}

int trie_start(t_trie * trie, char c){
    if(trie == NULL){
        return ERROR;
    }

    size_t index = char_to_index(c);
    if(index == 0){
        return ERROR;
    }

    t_node * root = (trie -> roots)[index];

    if(root == NULL){
        return ERROR;
    }

    (trie -> current) = root;

    return SUCCESS;
}

int trie_goto(t_trie * trie, char c){
    if(trie == NULL){
        return ERROR;
    }

    if((trie -> current) == NULL){
        return ERROR;
    }

    size_t index = char_to_index(c);
    if(index == 0){
        return ERROR;
    }

    t_node * next = (trie -> current -> nodes)[index];

    if(next == NULL){
        return ERROR;
    }

    (trie -> current) = next;

    return SUCCESS;
}

int trie_get(t_trie * trie, int * out_is_word){
    if(trie == NULL){
        return ERROR;
    }

    if((trie -> current) == NULL){
        return ERROR;
    }

    if(out_is_word != NULL){
        (*out_is_word) = (trie -> current -> is_word);
    }

    return SUCCESS;
}

int trie_reset(t_trie * trie){
    if(trie == NULL){
        return ERROR;
    }

    (trie -> current) = NULL;

    return SUCCESS;
}

int node_delete(t_node * node){
    if(node == NULL){
        return SUCCESS;
    }

    for(size_t i = 0; i < CHAR_CAPACITY; i++){
        if(node_delete((node -> nodes)[i])){
            return ERROR;
        }
    }

    free(node);

    return SUCCESS;
}

t_node * node_create(t_node * parent){
    t_node * node = malloc(sizeof(*node));
    if(node == NULL){
        perror("Couldn't allocate node");
        return NULL;
    }

    memset((node -> nodes), 0, sizeof(node -> nodes));
    (node -> is_word) = 0;
    (node -> parent) = parent;

    return node;
}

int word_is_valid(const char * word, size_t len){
    if(word == NULL){
        return 0;
    }

    if(word[0] == '\0'){
        return 0;
    }

    for(size_t i = 0; i < len; i++){
        if(!((word[i] >= 'A' && word[i] <= 'Z') || (word[i] >= 'a' && word[i] <= 'z'))){
            return 0;
        }

    }

    return 1;
}

// Returns 0 on error
size_t char_to_index(char c){
    if(c >= 'A' && c <= 'Z'){
        c += 32;
    }

    if(c < 'a' || c > 'z'){
        return 0;
    }

    size_t i = 0;

    i = c - 96;

    return i;
}

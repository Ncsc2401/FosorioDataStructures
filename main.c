#include <stdio.h>
#include <string.h>

#include "avl_tree.h"

#define BUFFER_SIZE 256

typedef enum e_op{
    OP_NULL,
    OP_GOTO,
    OP_PRINT,
    OP_REMOVE,
    OP_INSERT,
    OP_STOP,
    OP_HEIGHT,
    OP_DEPTH,
    OP_LIST,
} t_op;

#define PO_COMMAND_NULL "null"
#define PO_COMMAND_LEFT "left"
#define PO_COMMAND_RIGHT "right"
#define PO_COMMAND_PARENT "parent"
#define PO_COMMAND_LEFT_MOST "left_most"
#define PO_COMMAND_RIGHT_MOST "right_most"
#define PO_COMMAND_SUCCESSOR "successor"
#define PO_COMMAND_PREDECESSOR "predecessor"
#define PO_COMMAND_ROOT "root"
#define PO_COMMAND_CURRENT "current"

#define COMMAND_GOTO "goto"
#define COMMAND_PRINT "print"
#define COMMAND_INSERT "insert"
#define COMMAND_REMOVE "remove"
#define COMMAND_STOP "stop"
#define COMMAND_HEIGHT "height"
#define COMMAND_DEPTH "depth"
#define COMMAND_LIST "list"

t_op string_to_op(char * string);
t_avl_tree_dir get_options(char * string);

int compare(float a, float b){
    return b - a;
}

void print(float a, void * context){
    printf("%.2f", a);
}

int main(void){
    t_avl_tree * tree = avl_tree_create(compare);

    avl_tree_goto(tree, AVL_ROOT);

    char buffer[BUFFER_SIZE];
    buffer[0] = '\0';

    while(1){
        fgets(buffer, BUFFER_SIZE, stdin);

        char * token = strtok(buffer, " ");

        int result = 0;
        t_op op = string_to_op(token);
        token = strtok(NULL, " ");

        switch (op)
        {
            case OP_GOTO:{
                result = avl_tree_goto(tree, get_options(token));
                break;
            }
            case OP_PRINT:{
                float v;
                result = avl_tree_peek(tree, get_options(token), &v);

                if(!result){
                    printf("%.2f\n", v);
                }

                break;
            }
            case OP_INSERT:{
                result = 1;
                if(token != NULL){
                    t_data value = atof(token);
                    result = avl_tree_insert(tree, value);
                }
                break;
            }
            case OP_REMOVE:{
                result = avl_tree_remove(tree, get_options(token), NULL);
                break;
            }
            case OP_STOP:{
                return 0;
            }
            case OP_HEIGHT:{
                size_t height;
                result = avl_tree_get_height(tree, get_options(token), &height);

                if(!result){
                    printf("%zu\n", height);
                }
                break;
            }
            case OP_DEPTH:{
                size_t depth;
                result = avl_tree_get_depth(tree, get_options(token), &depth);

                if(!result){
                    printf("%zu\n", depth);
                }
                break;
            }
            case OP_LIST:{
                result = avl_tree_print(tree, AVL_ROOT, print, NULL);
                break;
            }
        }

        if(result){
            printf("ERROR\n");
        }
    }

    return 0;
}


t_avl_tree_dir get_options(char * string){
    if(string == NULL){
        printf("Unknown arg %s\n", string);
        return AVL_NULL;
    }

    for(size_t i = 0; i < strnlen(string, BUFFER_SIZE); i++){
        if(string[i] <= 32){
            string[i] = '\0';
        }
    }

    if(!strncmp(string, PO_COMMAND_NULL, strlen(PO_COMMAND_NULL))){
        return AVL_NULL;
    }
    else if(!strncmp(string, PO_COMMAND_LEFT_MOST, strlen(PO_COMMAND_LEFT_MOST))){
        return AVL_LEFT_MOST;
    }
    else if(!strncmp(string, PO_COMMAND_RIGHT_MOST, strlen(PO_COMMAND_RIGHT_MOST))){
        return AVL_RIGHT_MOST;
    }
    else if(!strncmp(string, PO_COMMAND_LEFT, strlen(PO_COMMAND_LEFT))){
        return AVL_LEFT;
    }
    else if(!strncmp(string, PO_COMMAND_RIGHT, strlen(PO_COMMAND_RIGHT))){
        return AVL_RIGHT;
    }
    else if(!strncmp(string, PO_COMMAND_SUCCESSOR, strlen(PO_COMMAND_SUCCESSOR))){
        return AVL_SUCCESSOR;
    }
    else if(!strncmp(string, PO_COMMAND_PREDECESSOR, strlen(PO_COMMAND_PREDECESSOR))){
        return AVL_PREDECESSOR;
    }
    else if(!strncmp(string, PO_COMMAND_PARENT, strlen(PO_COMMAND_PARENT))){
        return AVL_PARENT;
    }
    else if(!strncmp(string, PO_COMMAND_ROOT, strlen(PO_COMMAND_ROOT))){
        return AVL_ROOT;
    }
    else if(!strncmp(string, PO_COMMAND_CURRENT, strlen(PO_COMMAND_CURRENT))){
        return AVL_CURRENT;
    }
}

t_op string_to_op(char * string){
    if(string == NULL){
        printf("Unknown command %s\n", string);
        return OP_NULL;
    }

    for(size_t i = 0; i < strnlen(string, BUFFER_SIZE); i++){
        if(string[i] <= 32){
            string[i] = '\0';
        }
    }

    if(!strncmp(string, COMMAND_PRINT, strlen(COMMAND_PRINT))){
        return OP_PRINT;
    }
    else if(!strncmp(string, COMMAND_REMOVE, strlen(COMMAND_REMOVE))){
        return OP_REMOVE;
    }
    else if(!strncmp(string, COMMAND_STOP, strlen(COMMAND_STOP))){
        return OP_STOP;
    }
    else if(!strncmp(string, COMMAND_HEIGHT, strlen(COMMAND_HEIGHT))){
        return OP_HEIGHT;
    }
    else if(!strncmp(string, COMMAND_DEPTH, strlen(COMMAND_DEPTH))){
        return OP_DEPTH;
    }
    else if(!strncmp(string, COMMAND_LIST, strlen(COMMAND_LIST))){
        return OP_LIST;
    }
    else if(!strncmp(string, COMMAND_INSERT, strlen(COMMAND_INSERT))){
        return OP_INSERT;
    }
    else if(!strncmp(string, COMMAND_GOTO, strlen(COMMAND_GOTO))){
        return OP_GOTO;
    }

    return OP_NULL;

}
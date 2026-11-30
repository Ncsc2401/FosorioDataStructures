#include <stdio.h>
#include <string.h>

#include "avl_tree.h"

#define BUFFER_SIZE 256

typedef enum e_op{
    OP_NULL,
    OP_GOTO_LEFT,
    OP_GOTO_RIGHT,
    OP_GOTO_ROOT,
    OP_GOTO_PARENT,
    OP_GOTO_LEFT_MOST,
    OP_GOTO_RIGHT_MOST,
    OP_GOTO_SUCCESSOR,
    OP_GOTO_PREDECESSOR,
    OP_PRINT,
    OP_REMOVE,
    OP_STOP,
    OP_HEIGHT,
    OP_DEPTH,
    OP_LIST,
} t_op;

#define COMMAND_NULL "null"
#define COMMAND_LEFT "left"
#define COMMAND_RIGHT "right"
#define COMMAND_PARENT "parent"
#define COMMAND_LEFT_MOST "left_most"
#define COMMAND_RIGHT_MOST "right_most"
#define COMMAND_SUCCESSOR "successor"
#define COMMAND_PREDECESSOR "predecessor"
#define COMMAND_ROOT "root"
#define COMMAND_PRINT "print"
#define COMMAND_REMOVE "remove"
#define COMMAND_STOP "stop"
#define COMMAND_HEIGHT "height"
#define COMMAND_DEPTH "depth"
#define COMMAND_LIST "list"

t_op string_to_op(char * string);

int compare(float a, float b){
    return b - a;
}

void print(float a, void * context){
    printf("%.2f", a);
}

int main(void){
    t_avl_tree * tree = avl_tree_create(compare);

    avl_tree_insert(tree, 1);
    avl_tree_insert(tree, 2);
    avl_tree_insert(tree, 3);
    avl_tree_insert(tree, 4);
    avl_tree_insert(tree, 5);
    avl_tree_insert(tree, 6);
    avl_tree_insert(tree, 7);

    avl_tree_goto(tree, AVL_ROOT);

    char buffer[BUFFER_SIZE];
    buffer[0] = '\0';

    while(1){
        fgets(buffer, BUFFER_SIZE, stdin);

        for(size_t i = 0; i < BUFFER_SIZE; i++){
            if(buffer[i] <= 32){
                buffer[i] = '\0';
            }
        }

        int result = 0;
        t_op op = string_to_op(buffer);
        switch (op)
        {
            case OP_NULL:{
                result = avl_tree_goto(tree, AVL_NULL);
                break;
            }
            case OP_GOTO_LEFT:{
                result = avl_tree_goto(tree, AVL_LEFT);
                break;
            }
            case OP_GOTO_RIGHT:{
                result = avl_tree_goto(tree, AVL_RIGHT);
                break;
            }
            case OP_GOTO_ROOT:{
                result = avl_tree_goto(tree, AVL_ROOT);
                break;
            }
            case OP_GOTO_PARENT:{
                result = avl_tree_goto(tree, AVL_PARENT);
                break;
            }
            case OP_GOTO_LEFT_MOST:{
                result = avl_tree_goto(tree, AVL_LEFT_MOST);
                break;
            }
            case OP_GOTO_RIGHT_MOST:{
                result = avl_tree_goto(tree, AVL_RIGHT_MOST);
                break;
            }
            case OP_GOTO_SUCCESSOR:{
                result = avl_tree_goto(tree, AVL_SUCCESSOR);
                break;
            }
            case OP_GOTO_PREDECESSOR:{
                result = avl_tree_goto(tree, AVL_PREDECESSOR);
                break;
            }
            case OP_PRINT:{
                float v;
                result = avl_tree_peek(tree, AVL_CURRENT, &v);

                if(!result){
                    printf("%.2f\n", v);
                }

                break;
            }
            case OP_REMOVE:{
                result = avl_tree_remove(tree, AVL_CURRENT, NULL);
                break;
            }
            case OP_STOP:{
                return 0;
            }
            case OP_HEIGHT:{
                size_t height;
                result = avl_tree_get_height(tree, AVL_CURRENT, &height);

                if(!result){
                    printf("%zu\n", height);
                }
                break;
            }
            case OP_DEPTH:{
                size_t depth;
                result = avl_tree_get_depth(tree, AVL_CURRENT, &depth);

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

t_op string_to_op(char * string){
    if(string == NULL){
        return OP_NULL;
    }

    if(!strncmp(string, COMMAND_NULL, strlen(COMMAND_NULL))){
        return OP_NULL;
    }
    else if(!strncmp(string, COMMAND_LEFT_MOST, strlen(COMMAND_LEFT_MOST))){
        return OP_GOTO_LEFT_MOST;
    }
    else if(!strncmp(string, COMMAND_RIGHT_MOST, strlen(COMMAND_RIGHT_MOST))){
        return OP_GOTO_RIGHT_MOST;
    }
    else if(!strncmp(string, COMMAND_LEFT, strlen(COMMAND_LEFT))){
        return OP_GOTO_LEFT;
    }
    else if(!strncmp(string, COMMAND_RIGHT, strlen(COMMAND_RIGHT))){
        return OP_GOTO_RIGHT;
    }
    else if(!strncmp(string, COMMAND_SUCCESSOR, strlen(COMMAND_SUCCESSOR))){
        return OP_GOTO_SUCCESSOR;
    }
    else if(!strncmp(string, COMMAND_PREDECESSOR, strlen(COMMAND_PREDECESSOR))){
        return OP_GOTO_PREDECESSOR;
    }
    else if(!strncmp(string, COMMAND_PARENT, strlen(COMMAND_PARENT))){
        return OP_GOTO_PARENT;
    }
    else if(!strncmp(string, COMMAND_ROOT, strlen(COMMAND_ROOT))){
        return OP_GOTO_ROOT;
    }
    else if(!strncmp(string, COMMAND_PRINT, strlen(COMMAND_PRINT))){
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

    return OP_NULL;

}
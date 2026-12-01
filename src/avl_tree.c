#include <stdio.h>

#include "avl_tree.h"

#define TRUE 1
#define FALSE 0

#define ERROR 1
#define SUCCESS 0

typedef enum e_avl_balance_factor {
    AVL_UNBALANCED_LEFT = 2,
    AVL_GREATER_LEFT = 1,
    AVL_BALANCED = 0,
    AVL_GREATER_RIGHT = -1,
    AVL_UNBALANCED_RIGHT = -2,
    AVL_UNKNOWN
} t_avl_balance_factor;

typedef struct s_node {
    t_data value;
    
    struct s_node * parent;
    struct s_node * left;
    struct s_node * right;

    size_t height;
} t_node;

typedef struct s_avl_tree {
    t_node * root;
    t_node * current; // Cursor
    int (*compare_function)(t_data, t_data); // > 0 => Right; < 0 => Left; == 0 => Equal/Error
} t_avl_tree;

typedef struct {
    t_avl_tree * copy_tree;
    int status;
}  t_copy_context;

typedef struct {
    t_node * node;
    int has;
} t_has_context;

typedef struct {
    t_node * reference;
    void * context;
    void (*print)(t_data, void *);
} t_print_context;

// PROTOTYPES
// MAIN

t_avl_tree * avl_tree_create(int (*compare_function)(t_data, t_data));
int avl_tree_copy(const t_avl_tree * source, t_avl_tree_dir where, t_avl_tree * destiny, void (*destructor)(t_data));
int avl_tree_clear(t_avl_tree * tree, void (*destructor)(t_data));
int avl_tree_delete(t_avl_tree * tree, void (*destructor)(t_data));
int avl_tree_insert(t_avl_tree * tree, t_data value);
int avl_tree_has(const t_avl_tree * tree, t_avl_tree_dir from, t_data value);
int avl_tree_is_leaf(const t_avl_tree * tree, t_avl_tree_dir where);
int avl_tree_get_size(const t_avl_tree * tree, t_avl_tree_dir from, size_t * out);
int avl_tree_get_height(const t_avl_tree * tree, t_avl_tree_dir from, size_t * out);
int avl_tree_count_leaves(const t_avl_tree * tree, t_avl_tree_dir from, size_t * out);
int avl_tree_goto(t_avl_tree * tree, t_avl_tree_dir dir);
int avl_tree_find(t_avl_tree * tree, t_data value, size_t * out_depth);
int avl_tree_peek(const t_avl_tree * tree, t_avl_tree_dir dir, t_data * out);
int avl_tree_foreach(const t_avl_tree * tree, t_avl_tree_traverse traverse_method, t_avl_tree_dir from, void (*func)(t_data, void *), void * context);
int avl_tree_remove(t_avl_tree * tree, t_avl_tree_dir where, void (*destructor)(t_data));
int avl_tree_is_empty(const t_avl_tree * tree);
int avl_tree_get_depth(const t_avl_tree * tree, t_avl_tree_dir from, size_t * out);
int avl_tree_print(const t_avl_tree * tree, t_avl_tree_dir where, void (*print)(t_data, void *), void * context);

// HELPERS

static t_avl_tree_dir value_dir(t_data value, t_node * node, int (*compare_function)(t_data, t_data));
static t_avl_tree_dir node_dir(t_node * parent, t_node * node);
static int node_print_subtree(t_node * node, void (*print)(t_data, void *), void * context);
static int node_rotate_left(t_avl_tree * tree, t_node * node);
static int node_rotate_right(t_avl_tree * tree, t_node * node);
static int node_count_size(t_node * node, size_t * out);
static size_t node_get_height(t_node * node);
static size_t node_count_height(t_node * node);
static int node_rebalance(t_avl_tree * tree, t_node * node);
static int node_recalculate_height(t_node * node, int recursively);
static int node_count_leaves(t_node * node, size_t * out);
static int node_count_depth(t_node * node, size_t * out);
static int node_get_from_dir(const t_avl_tree * tree, t_avl_tree_dir dir, t_node ** out);
static int node_detach_from_parent(t_node * node);
static int node_detach(t_node * node);
static int node_swap_values(t_node * a, t_node * b);
static int node_is_leaf(t_node * node);
static int node_set_left(t_node * parent, t_node * node);
static int node_set_right(t_node * parent, t_node * node);
static int node_remove(t_node * node, void (*destructor)(t_data), t_node * current, int * out_current_removed);
static int node_find(t_node * from, t_data value, int (*compare_function)(t_data, t_data), t_node ** out, size_t * out_depth);
static int subtree_has_node(t_node * node, t_node * what);
static int node_get_left_most(t_node * from, t_node ** out);
static int node_get_right_most(t_node * from, t_node ** out);
static int node_foreach_pre_order(t_node * start, void (*func)(t_data, void *), void * context);
static int node_foreach_in_order(t_node * start, void (*func)(t_data, void *), void * context);
static int node_foreach_pos_order(t_node * start, void (*func)(t_data, void *), void * context);
static int node_foreach_node_pre_order(t_node * start, void (*func)(t_node *, void *), void * context);
static int node_get_successor(t_node * start, t_node ** out, int search_parents);
static int node_get_predecessor(t_node * start, t_node ** out, int search_parents);
static t_node * node_create(t_data value);

// HELPER HELPERS

static void subtree_print_func(t_node * node, void * context);
static void count_func(t_data value, void * context);
static void copy_func(t_data value, void * context);
static void count_leaves_func(t_node * node, void * context);
static void subtree_has_node_func(t_node * node, void * context);

// END PROTOTYPES

/*
    Creates an avl tree
*/
t_avl_tree * avl_tree_create(int (*compare_function)(t_data, t_data)){
    if(compare_function == NULL){
        return NULL;
    }

    t_avl_tree * tree = malloc(sizeof(*tree));
    if(tree == NULL){
        perror("Couldn't allocate tree");
        return NULL;
    }

    (tree -> current) = NULL;
    (tree -> root) = NULL;
    (tree -> compare_function) = compare_function;

    return tree;
}

/*
    Copies an avl tree from source to destiny.
    where direction indicates the subtree to be copied, setting it to AVL_ROOT will copy the entire tree.
    destructor is applied to destiny old content
*/
int avl_tree_copy(const t_avl_tree * source, t_avl_tree_dir where, t_avl_tree * destiny, void (*destructor)(t_data)){
    if(source == NULL){
        return ERROR;
    }

    if(destiny == NULL){
        return ERROR;
    }

    if(source == destiny){
        return ERROR;
    }

    t_node * node = NULL;
    if(node_get_from_dir(source, where, &node)){
        return ERROR;
    }

    if(avl_tree_clear(destiny, destructor)){
        return ERROR;
    }

    (destiny -> compare_function) = (source -> compare_function);

    t_copy_context copy_context = {
        destiny, SUCCESS
    };

    if(node_foreach_pre_order(node, copy_func, &copy_context)){
        return ERROR;
    }

    return copy_context.status;
}

/*
    Removes all nodes in tree
*/
int avl_tree_clear(t_avl_tree * tree, void (*destructor)(t_data)){
    if(tree == NULL){
        return ERROR;
    }

    t_node * node = (tree -> root);

    while(node != NULL){
        if(node_is_leaf(node)){
            t_node * previous = node;
            node = (node -> parent);

            node_detach_from_parent(previous);

            if(destructor != NULL){
                destructor(previous -> value);
            }

            free(previous);
            continue;
        }

        if((node -> left) != NULL){
            node = (node -> left);
            continue;
        }
        else if((node -> right) != NULL){
            node = (node -> right);
            continue;
        }
    }

    (tree -> root) = NULL;
    (tree -> current) = NULL;

    return SUCCESS;
}

/*
    Deletes a tree.
    May use a destructor for destroying the data. Can be NULL if it is unused.
*/
int avl_tree_delete(t_avl_tree * tree, void (*destructor)(t_data)){
    if(tree == NULL){
        return ERROR;
    }

    if(avl_tree_clear(tree, destructor)){
        return ERROR;
    }

    free(tree);

    return SUCCESS;
}

/*
    Inserts a value to a tree.
    Cursor will point the new node if it was set to NULL.
*/
int avl_tree_insert(t_avl_tree * tree, t_data value){
    if(tree == NULL){
        return ERROR;
    }

    if((tree -> root) == NULL){
        t_node * new_root = node_create(value);
        if(new_root == NULL){
            return ERROR;
        }

        (tree -> root) = new_root;
        (tree -> current) = new_root;
        return SUCCESS;
    }

    t_avl_tree_dir dir = AVL_NULL;
    t_node * node = (tree -> root);
    t_node * previous = NULL;
    while(node != NULL){
        dir = value_dir(value, node, (tree -> compare_function));
        previous = node;

        switch(dir){
            case(AVL_LEFT):{
                node = (node -> left);
                break;
            }

            case(AVL_RIGHT):{
                node = (node -> right);
                break;
            }

            default:{
                return ERROR;
            }
        }
    }

    t_node * new_node = node_create(value);
    if(new_node == NULL){
        return ERROR;
    }

    switch(dir){
        case(AVL_LEFT):{
            if(node_set_left(previous, new_node)){
                return ERROR;
            }
            break;
        }

        case(AVL_RIGHT):{
            if(node_set_right(previous, new_node)){
                return ERROR;
            }
            break;
        }
        default:{
            return ERROR;
        }
    }

    if((tree -> current) == NULL){
        (tree -> current) = new_node;
    }

    if(node_rebalance(tree, previous)){
        return ERROR;
    }

    return SUCCESS;
}

/*
    Returns TRUE if the subtree has a given value.
    from direction indicates the subtree.
    Also returns FALSE on errors.
*/
int avl_tree_has(const t_avl_tree * tree, t_avl_tree_dir from, t_data value){
    if(tree == NULL){
        return FALSE;
    }

    t_node * node = NULL;
    if(node_get_from_dir(tree, from, &node)){
        return FALSE;
    }

    if(node == NULL){
        return FALSE;
    }

    if(node_find(node, value, (tree -> compare_function), NULL, NULL)){
        return FALSE;
    }

    return TRUE;
}

/*
    Returns TRUE if given node is a leaf.
    where direction indicates the subtree.
    Also returns FALSE on errors.
*/
int avl_tree_is_leaf(const t_avl_tree * tree, t_avl_tree_dir where){
    if(tree == NULL){
        return FALSE;
    }

    t_node * node = NULL;
    if(node_get_from_dir(tree, where, &node)){
        return FALSE;
    }

    if(node == NULL){
        return FALSE;
    }

    return node_is_leaf(node);
}

/*
    Returns the size of a subtree.
    from direction indicates the subtree, setting it to AVL_ROOT will find the size of the entire tree.
*/
int avl_tree_get_size(const t_avl_tree * tree, t_avl_tree_dir from, size_t * out){
    if(tree == NULL){
        return ERROR;
    }

    t_node * node = NULL;
    if(node_get_from_dir(tree, from, &node)){
        return ERROR;
    }

    size_t size = 0;
    if(node_count_size(node, &size)){
        return ERROR;
    }

    if(out != NULL){
        (*out) = size;
    }

    return SUCCESS;
}

/*
    Returns the height of a node (distance from farthest leaf)
    from direction idicates the node
    Leaves have height 1
    Is the inverse of depth
    Returns 0 for NULL nodes
*/
int avl_tree_get_height(const t_avl_tree * tree, t_avl_tree_dir from, size_t * out){
    if(tree == NULL){
        return ERROR;
    }

    t_node * node = NULL;
    if(node_get_from_dir(tree, from, &node)){
        return ERROR;
    }

    size_t height = (node -> height);

    if(out != NULL){
        (*out) = height;
    }

    return SUCCESS;
}

/*
    Returns the depth of a node (distance from root)
    from direction indicates the node
    Root has depth 1
    Is the inverse of height
*/
int avl_tree_get_depth(const t_avl_tree * tree, t_avl_tree_dir from, size_t * out){
    if(tree == NULL){
        return ERROR;
    }

    t_node * node = NULL;
    if(node_get_from_dir(tree, from, &node)){
        return ERROR;
    }

    size_t depth = 0;
    if(node_count_depth(node, &depth)){
        return ERROR;
    }

    if(out != NULL){
        (*out) = depth;
    }

    return SUCCESS;
}

/*
    Returns the amount of leaves in a subtree.
    from direction indicates the subtree.
*/
int avl_tree_count_leaves(const t_avl_tree * tree, t_avl_tree_dir from, size_t * out){
    if(tree == NULL){
        return ERROR;
    }

    t_node * node = NULL;
    if(node_get_from_dir(tree, from, &node)){
        return ERROR;
    }

    size_t leaves = 0;
    if(node_count_leaves(node, &leaves)){
        return ERROR;
    }

    if(out != NULL){
        (*out) = leaves;
    }

    return SUCCESS;
}

/*
    Moves the cursor to a given position.
    dir direction indicates the position.
    AVL_NULL can be used to clear the cursor.
*/
int avl_tree_goto(t_avl_tree * tree, t_avl_tree_dir dir){
    if(tree == NULL){
        return ERROR;
    }

    t_node * node = NULL;
    if(node_get_from_dir(tree, dir, &node)){
        return ERROR;
    }

    (tree -> current) = node;

    return SUCCESS;
}

/*
    Moves the cursor if it finds a node with a given value.
*/
int avl_tree_find(t_avl_tree * tree, t_data value, size_t * out_depth){
    if(tree == NULL){
        return ERROR;
    }

    t_node * node = NULL;
    if(node_find((tree -> root), value, (tree -> compare_function), &node, out_depth)){
        return ERROR;
    }

    (tree -> current) = node;
    return SUCCESS;
}

/*
    Returns the value of a given node.
    dir direction indicates the node.
    AVL_CURRENT can be used to check the current value of the cursor.
*/
int avl_tree_peek(const t_avl_tree * tree, t_avl_tree_dir dir, t_data * out){
    if(tree == NULL){
        return ERROR;
    }

    t_node * node = NULL;
    if(node_get_from_dir(tree, dir, &node)){
        return ERROR;
    }

    if(node == NULL){
        return ERROR;
    }

    if(out != NULL){
        (*out) = (node -> value);
    }

    return SUCCESS;
}

/*
    Applies a function for every value in a subtree.
    traverse_method indicates how the it will traverse the tree.
    from direction indicates the subtree.
    func is the function that will be applied. The [void *] parameter is functions that require additional context
    context if the context given to the func. May be NULL if it will not be used.
    For examples, check the avl_tree.c helper helpers section.
*/
int avl_tree_foreach(const t_avl_tree * tree, t_avl_tree_traverse traverse_method, t_avl_tree_dir from, void (*func)(t_data, void *), void * context){
    if(tree == NULL){
        return ERROR;
    }

    t_node * node = NULL;
    if(node_get_from_dir(tree, from, &node)){
        return ERROR;
    }

    switch(traverse_method){
        case AVL_INORDER:{
            if(node_foreach_in_order(node, func, context)){
                return ERROR;
            }
            break;
        }

        case AVL_POSTORDER:{
            if(node_foreach_pos_order(node, func, context)){
                return ERROR;
            }
            break;
        }

        case AVL_PREORDER:{
            if(node_foreach_pre_order(node, func, context)){
                return ERROR;
            }
            break;
        }

        default:{
            return ERROR;
        }
    }

    return SUCCESS;
}

/*
    Removes a node.
    where direction indicates the node
    A destructor function may be passed to destroy the data.
*/
int avl_tree_remove(t_avl_tree * tree, t_avl_tree_dir where, void (*destructor)(t_data)){
    if(tree == NULL){
        return ERROR;
    }

    t_node * node = NULL;
    if(node_get_from_dir(tree, where, &node)){
        return ERROR;
    }

    t_node * replacement = NULL;
    t_node * child = NULL;
    if(!node_get_successor(node, &replacement, FALSE)){
        if(node_swap_values(node, replacement)){
            return ERROR;
        }

        if((replacement -> parent) != NULL){
            if((replacement -> left) != NULL){
                child = (replacement -> left);
            }
            else if((replacement -> right) != NULL){
                child = (replacement -> right);
            }
        }
    }
    else if(!node_get_predecessor(node, &replacement, FALSE)){
        if(node_swap_values(node, replacement)){
            return ERROR;
        }

        if((replacement -> parent) != NULL){
            if((replacement -> left) != NULL){
                child = (replacement -> left);
            }
            else if((replacement -> right) != NULL){
                child = (replacement -> right);
            }
        }
    }
    else if(node_is_leaf(node)){
        replacement = node;
    }
    else{
        return ERROR;
    }

    t_node * replacement_parent = (replacement -> parent);

    t_avl_tree_dir replacement_dir = node_dir((replacement -> parent), replacement);
    switch(replacement_dir){
        case AVL_LEFT:{
            node_set_left((replacement -> parent), child);
            break;
        }
        case AVL_RIGHT:{
            node_set_right((replacement -> parent), child);
            break;
        }
        case AVL_NULL:{
            break;
        }
        default:{
            return ERROR;
        }
    }

    if((tree -> root) == replacement){
        (tree -> root) = NULL;
    }

    if(node_detach(replacement)){
        return ERROR;
    }
    
    t_node * current = (tree -> current);
    if(current == node){
        (tree -> current) = NULL;
    }
    else if(current == replacement){
        (tree -> current) = node;
    }

    if(node_remove(replacement, destructor, (tree -> current), NULL)){
        return ERROR;
    }

    if(node_rebalance(tree, replacement_parent)){
        return ERROR;
    }

    return SUCCESS;
}

/*
    Returns TRUE if a tree is empty
*/
int avl_tree_is_empty(const t_avl_tree * tree){
    if(tree == NULL){
        return TRUE;
    }

    if((tree -> root) == NULL){
        return TRUE;
    }

    return FALSE;
}

/*
    Prints the tree.
    where direction indicates the start
*/
int avl_tree_print(const t_avl_tree * tree, t_avl_tree_dir where, void (*print)(t_data, void *), void * context){
    if(tree == NULL){
        return ERROR;
    }

    if(print == NULL){
        return ERROR;
    }

    t_node * node = NULL;
    if(node_get_from_dir(tree, where, &node)){
        return ERROR;
    }

    if(node_print_subtree(node, print, context)){
        return ERROR;
    }

    return SUCCESS;
}

// HELPERS

static t_avl_tree_dir value_dir(t_data value, t_node * node, int (*compare_function)(t_data, t_data)){
    if(node == NULL){
        return AVL_NULL;
    }

    if(compare_function == NULL){
        return AVL_NULL;
    }

    int compare_result = compare_function(value, (node -> value));

    if(compare_result < 0){
        return AVL_LEFT;
    }
    else if(compare_result > 0){
        return AVL_RIGHT;
    } 
    else {
        return AVL_CURRENT;
    }
}

static t_avl_tree_dir node_dir(t_node * parent, t_node * node){
    if(parent == NULL){
        return AVL_NULL;
    }

    if(node == NULL){
        return AVL_NULL;
    }

    if(node == parent){
        return AVL_CURRENT;
    }

    if((parent -> left) == node){
        return AVL_LEFT;
    }
    else if((parent -> right) == node){
        return AVL_RIGHT;
    }

    return AVL_NULL;
}

static t_avl_balance_factor node_get_balance_factor(t_node * node){
    if(node == NULL){
        return AVL_UNKNOWN;
    }

    long left = node_get_height(node -> left);
    long right = node_get_height(node -> right);

    long balance = left - right;

    if(balance == 0){
        return AVL_BALANCED;
    }
    else if(balance == 1){
        return AVL_GREATER_LEFT;
    }
    else if(balance == -1){
        return AVL_GREATER_RIGHT;
    }
    else if(balance > 1){
        return AVL_UNBALANCED_LEFT;
    }
    else if(balance < -1){
        return AVL_UNBALANCED_RIGHT;
    }

    return AVL_UNKNOWN;
}

static int node_print_subtree(t_node * node, void (*print)(t_data, void *), void * context){
    if(node == NULL){
        return ERROR;
    }

    if(print == NULL){
        return ERROR;
    }

    t_print_context print_context = {
        .print = print,
        .reference = node,
        .context = context
    };

    if(node_foreach_node_pre_order(node, subtree_print_func, &print_context)){
        return ERROR;
    }

    return SUCCESS;
}

static int node_rotate_left(t_avl_tree * tree, t_node * node){
    if(tree == NULL){
        return ERROR;
    }

    if(node == NULL){
        return ERROR;
    }

    t_node * pivot = (node -> right);

    if(pivot == NULL){
        return ERROR;
    }

    t_node * parent = (node -> parent);
    t_node * middle = (pivot -> left);

    // Root
    if(parent == NULL){
        (tree -> root) = pivot;
    }
    else{
        t_avl_tree_dir dir = node_dir(parent, node);
        switch(dir){
            case AVL_LEFT:{
                (parent -> left) = pivot;
                break;
            }
            case AVL_RIGHT:{
                (parent -> right) = pivot;
                break;
            }
            default:{
                return ERROR;
            }
        }
    }

    (pivot -> parent) = parent;

    (node -> right) = middle;

    if(middle != NULL){
        (middle -> parent) = node;
    }
    
    (pivot -> left) = node;
    (node -> parent) = pivot;

    if(node_recalculate_height(node, FALSE)){
        return ERROR;
    }

    if(node_recalculate_height(pivot, FALSE)){
        return ERROR;
    }

    return SUCCESS;
}

static int node_rotate_right(t_avl_tree * tree, t_node * node){
    if(tree == NULL){
        return ERROR;
    }

    if(node == NULL){
        return ERROR;
    }

    t_node * pivot = (node -> left);

    if(pivot == NULL){
        return ERROR;
    }

    t_node * parent = (node -> parent);
    t_node * middle = (pivot -> right);

    // Root
    if(parent == NULL){
        (tree -> root) = pivot;
    }
    else{
        t_avl_tree_dir dir = node_dir(parent, node);
        switch(dir){
            case AVL_LEFT:{
                (parent -> left) = pivot;
                break;
            }
            case AVL_RIGHT:{
                (parent -> right) = pivot;
                break;
            }
            default:{
                return ERROR;
            }
        }
    }

    (pivot -> parent) = parent;

    (node -> left) = middle;

    if(middle != NULL){
        (middle -> parent) = node;
    }
    
    (pivot -> right) = node;
    (node -> parent) = pivot;

    if(node_recalculate_height(node, FALSE)){
        return ERROR;
    }

    if(node_recalculate_height(pivot, FALSE)){
        return ERROR;
    }
    
    return SUCCESS;
}

static int node_count_size(t_node * node, size_t * out){
    size_t size = 0;
    if(node_foreach_in_order(node, count_func, &size)){
        return ERROR;
    }

    if(out != NULL){
        (*out) = size;
    }

    return SUCCESS;
}

static int node_count_leaves(t_node * node, size_t * out){
    size_t leaves = 0;
    if(node_foreach_node_pre_order(node, count_leaves_func, &leaves)){
        return ERROR;
    }

    if(out != NULL){
        (*out) = leaves;
    }

    return SUCCESS;
}

static size_t node_get_height(t_node * node){
    if(node == NULL){
        return 0;
    }

    return (node -> height);
}

static size_t node_count_height(t_node * node){
    
    if(node == NULL){
        return 0;
    }

    size_t left = node_get_height(node -> left);
    size_t right = node_get_height(node -> right);

    return 1 + ((left > right) ? left : right);
}

static int node_recalculate_height(t_node * node, int recursively){
    if(node == NULL){
        return ERROR;
    }

    if(recursively == FALSE){
        (node -> height) = node_count_height(node);
        return SUCCESS;
    }

    t_node * current = node;
    while(current != NULL){
        (current -> height) = node_count_height(current);
        current = (current -> parent);
    }

    return SUCCESS;
}

static int node_rebalance(t_avl_tree * tree, t_node * node){
    if(tree == NULL){
        return ERROR;
    }

    if(node == NULL){
        return SUCCESS;
    }

    t_node * current = node;
    while(current != NULL){
        if(node_recalculate_height(current, FALSE)){
            return ERROR;
        }

        t_avl_balance_factor balance = node_get_balance_factor(current);
        
        switch(balance){
            case AVL_UNBALANCED_LEFT:{
                if(node_get_balance_factor(current -> left) < 0){
                    if(node_rotate_left(tree, (current -> left))){
                        return ERROR;
                    }
                }

                if(node_rotate_right(tree, current)){
                    return ERROR;
                }

                break;
            }

            case AVL_UNBALANCED_RIGHT:{
                if(node_get_balance_factor(current -> right) > 0){
                    if(node_rotate_right(tree, (current -> right))){
                        return ERROR;
                    }
                }

                if(node_rotate_left(tree, current)){
                    return ERROR;
                }
                break;
            }
        }

        current = (current -> parent);
    }

    return SUCCESS;
}

static int node_count_depth(t_node * node, size_t * out){
    if(node == NULL){
        return ERROR;
    }

    size_t depth = 1;
    while((node -> parent) != NULL){
        depth++;
        node = (node -> parent);
    }

    if(out != NULL){
        (*out) = depth;
    }

    return SUCCESS;
}

static int node_get_from_dir(const t_avl_tree * tree, t_avl_tree_dir dir, t_node ** out){
    if(tree == NULL){
        return ERROR;
    }

    t_node * current = (tree -> current);

    t_node * node = NULL;
    switch(dir){
        case AVL_NULL:{
            node = NULL;
            break;
        }

        case AVL_CURRENT:{
            node = (tree -> current);
            break;
        }
        
        case AVL_ROOT:{
            node = (tree -> root);
            break;
        }

        case AVL_LEFT: {
            if(current == NULL || (current -> left) == NULL){
                return ERROR;
            }

            node = (current -> left);
            break;
        }

        case AVL_RIGHT:{
            if(current == NULL || (current -> right) == NULL){
                return ERROR;
            }

            node = (current -> right);
            break;
        }

        case AVL_PARENT:{
            if(current == NULL || (current -> parent) == NULL){
                return ERROR;
            }

            node = (current -> parent);
            break;
        }

        case AVL_LEFT_MOST:{
            if(node_get_left_most(current, &node)){
                return ERROR;
            }
            break;
        }

        case AVL_RIGHT_MOST:{
            if(node_get_right_most(current, &node)){
                return ERROR;
            }
            break;
        }

        case AVL_SUCCESSOR:{
            if(node_get_successor(current, &node, TRUE)){
                return ERROR;
            }
            break;
        }
        
        case AVL_PREDECESSOR:{
            if(node_get_predecessor(current, &node, TRUE)){
                return ERROR;
            }
            break;
        }
        
        default:{
            return ERROR;
        }
    }

    if(out != NULL){
        (*out) = node;
    }

    return SUCCESS;
}

static int node_detach_from_parent(t_node * node){
    if(node == NULL){
        return ERROR;
    }

    if((node -> parent) == NULL){
        return SUCCESS;
    }

    t_avl_tree_dir dir = node_dir((node -> parent), node);
    switch(dir){
        case AVL_LEFT:{
            (node -> parent -> left) = NULL;
            break;
        }
        case AVL_RIGHT:{
            (node -> parent -> right) = NULL;
            break;
        }
        case AVL_NULL:{
            break;
        }
        default:{
            return ERROR;
        }
    }

    if(node_recalculate_height((node -> parent), TRUE)){
        return ERROR;
    }

    (node -> parent) = NULL;
    return SUCCESS;
}

static int node_detach(t_node * node){
    if(node == NULL){
        return ERROR;
    }

    if(node_detach_from_parent(node)){
        return ERROR;
    }

    if((node -> left) != NULL && (node -> left -> parent) == node){
        (node -> left -> parent) = NULL;
    }

    if((node -> right) != NULL && (node -> right -> parent) == node){
        (node -> right -> parent) = NULL;
    }

    (node -> left) = NULL;
    (node -> right) = NULL;


    return SUCCESS;
}

static int node_swap_values(t_node * a, t_node * b){
    if(a == NULL){
        return ERROR;
    }

    if(b == NULL){
        return ERROR;
    }

    t_data temp = (a -> value);
    (a -> value) = (b -> value);
    (b -> value) = temp;

    return SUCCESS;
}

static int node_is_leaf(t_node * node){
    if(node == NULL){
        return FALSE;
    }

    return ((node -> left) == NULL && (node -> right) == NULL);
}

static int node_set_left(t_node * parent, t_node * node){
    if(parent == NULL){
        return ERROR;
    }

    if((parent -> left) == node){
        return SUCCESS;
    }

    if((parent -> left) != NULL && (parent -> left -> parent) == parent){
        if(node_detach_from_parent(parent -> left)){
            return ERROR;
        }
    }

    if(node != NULL){
        if(node_detach_from_parent(node)){
            return ERROR;
        }
    }

    (parent -> left) = node;

    if(node != NULL){
        (node -> parent) = parent;
    }

    return SUCCESS;
}

static int node_set_right(t_node * parent, t_node * node){
    if(parent == NULL){
        return ERROR;
    }

    if((parent -> right) == node){
        return SUCCESS;
    }

    if((parent -> right) != NULL && (parent -> right -> parent) == parent){
        if(node_detach_from_parent(parent -> right)){
            return ERROR;
        }
    }

    if(node != NULL){
        if(node_detach_from_parent(node)){
            return ERROR;
        }
    }

    (parent -> right) = node;

    if(node != NULL){
        (node -> parent) = parent;
    }

    return SUCCESS;
}

static int node_remove(t_node * node, void (*destructor)(t_data), t_node * current, int * out_current_removed){
    if(node == NULL){
        return ERROR;
    }

    int current_removed = FALSE;
    t_node * stop = (node -> parent);
    t_node * child_node = node;
    while(child_node != stop){
        if((child_node -> left) != NULL){
            child_node = (child_node -> left);
            continue;
        }
        else if((child_node -> right != NULL)){
            child_node = (child_node -> right);
            continue;
        }
        else{
            t_node * temp = child_node;
            child_node = (child_node -> parent);
            
            if(child_node != NULL){
                if((child_node -> left) == temp){
                    (child_node -> left) = NULL;
                }
                else{
                    (child_node -> right) = NULL;
                }
            }

            if(temp == current){
                current_removed = TRUE;
            }

            if(destructor != NULL){
                destructor(temp -> value);
            }
            free(temp);
        }
    }

    if(out_current_removed != NULL){
        (*out_current_removed) = current_removed;
    }

    return SUCCESS;
}

static int node_find(t_node * from, t_data value, int (*compare_function)(t_data, t_data), t_node ** out, size_t * out_depth){
    if(from == NULL){
        return ERROR;
    }

    if(compare_function == NULL){
        return ERROR;
    }

    size_t depth = 1;
    t_node * node = from;
    while(node != NULL){
        t_avl_tree_dir dir = value_dir(value, node, compare_function);

        switch (dir){
            case AVL_LEFT:{
                node = (node -> left);
                break;
            }

            case AVL_RIGHT:{
                node = (node -> right);
                break;
            }

            case AVL_CURRENT:{
                if(out != NULL){
                    (*out) = node;
                }
                if(out_depth != NULL){
                    (*out_depth) = depth;
                }
                return SUCCESS;
            }

            default:{
                return ERROR;
            }
        }

        depth++;
    }

    return ERROR;
}

static int subtree_has_node(t_node * node, t_node * what){
    if(node == NULL){
        return FALSE;
    }

    if(what == NULL){
        return FALSE;
    }

    t_has_context has_context = {
        what, FALSE
    };
    if(node_foreach_node_pre_order(node, subtree_has_node_func, &has_context)){
        return FALSE;
    }

    return has_context.has;
}

static int node_get_left_most(t_node * from, t_node ** out){
    if(from == NULL){
        return ERROR;
    }

    t_node * node = from;
    while((node -> left) != NULL){
        node = (node -> left);
    }
    
    if(out != NULL){
        (*out) = node;
    }

    return SUCCESS;
}

static int node_get_right_most(t_node * from, t_node ** out){
    if(from == NULL){
        return ERROR;
    }

    t_node * node = from;
    while((node -> right) != NULL){
        node = (node -> right);
    }
    
    if(out != NULL){
        (*out) = node;
    }

    return SUCCESS;
}

static int node_foreach_pre_order(t_node * start, void (*func)(t_data, void *), void * context){
    if(start == NULL){
        return SUCCESS;
    }

    if(func == NULL){
        return ERROR;
    }

    func(start -> value, context);
    if(node_foreach_pre_order(start -> left, func, context)){
        return ERROR;
    }
    if(node_foreach_pre_order(start -> right, func, context)){
        return ERROR;
    }

    return SUCCESS;
}

static int node_foreach_in_order(t_node * start, void (*func)(t_data, void *), void * context){
    if(start == NULL){
        return SUCCESS;
    }

    if(func == NULL){
        return ERROR;
    }

    if(node_foreach_in_order((start -> left), func, context)){
        return ERROR;
    }
    func(start -> value, context);
    if(node_foreach_in_order((start -> right), func, context)){
        return ERROR;
    }

    return SUCCESS;
}

static int node_foreach_pos_order(t_node * start, void (*func)(t_data, void *), void * context){
    if(start == NULL){
        return SUCCESS;
    }

    if(func == NULL){
        return ERROR;
    }

    if(node_foreach_pos_order(start -> left, func, context)){
        return ERROR;
    }
    if(node_foreach_pos_order(start -> right, func, context)){
        return ERROR;
    }
    func(start -> value, context);

    return SUCCESS;
}

static int node_foreach_node_pre_order(t_node * start, void (*func)(t_node *, void *), void * context){
    if(start == NULL){
        return SUCCESS;
    }

    if(func == NULL){
        return ERROR;
    }

    func(start, context);
    if(node_foreach_node_pre_order(start -> left, func, context)){
        return ERROR;
    }
    if(node_foreach_node_pre_order(start -> right, func, context)){
        return ERROR;
    }

    return SUCCESS;
}

static int node_get_successor(t_node * start, t_node ** out, int search_parents){
    if(start == NULL){
        return ERROR;
    }

    t_node * successor = NULL;
    if((start -> right) != NULL){
        node_get_left_most((start -> right), &successor);
    }
    else if(search_parents){
        t_node * node = start;
        while((node -> parent) != NULL){
            t_avl_tree_dir dir = node_dir((node -> parent), node);
            if(dir == AVL_LEFT){
                successor = (node -> parent);
                break;
            }

            node = (node -> parent);
        }
    }

    if(successor == NULL){
        return ERROR;
    }

    if(out != NULL){
        (*out) = successor;
    }

    return SUCCESS;
}

static int node_get_predecessor(t_node * start, t_node ** out, int search_parents){
    if(start == NULL){
        return ERROR;
    }

    t_node * predecessor = NULL;
    if((start -> left) != NULL){
        node_get_right_most((start -> left), &predecessor);
    }
    else if(search_parents){
        t_node * node = start;
        while((node -> parent) != NULL){
            if((node -> parent -> right) == node){
                predecessor = (node -> parent);
                break;
            }

            node = (node -> parent);
        }
    }

    if(predecessor == NULL){
        return ERROR;
    }

    if(out != NULL){
        (*out) = predecessor;
    }

    return SUCCESS;
}

static t_node * node_create(t_data value){
    t_node * node = malloc(sizeof(*node));
    if(node == NULL){
        return NULL;
    }

    (node -> parent) = NULL;
    (node -> value) = value;
    (node -> right) = NULL;
    (node -> left) = NULL;
    (node -> height) = 1;

    return node;
}

// HELPER HELPERS

static void count_func(t_data value, void * context){
    size_t * counter = context;
    (*counter)++;
}

static void copy_func(t_data value, void * context){
    t_copy_context * copy_context = context;
    
    t_avl_tree * copy_tree = (copy_context -> copy_tree);
    if(avl_tree_insert(copy_tree, value)){
        (copy_context -> status) = ERROR;
    }
}

static void count_leaves_func(t_node * node, void * context){
    size_t * leaves = context;
    if(node_is_leaf(node)){
        (*leaves)++;
    }
}

static void subtree_has_node_func(t_node * node, void * context){
    t_has_context * has_context = context;

    if(node == (has_context -> node)){
        (has_context -> has) = TRUE;
    }
}

static void subtree_print_func(t_node * node, void * context){
    t_print_context * print_context = context;

    if(node == NULL){
        return;
    }

    size_t depth = 0;
    t_node * n = node;
    while(n != (print_context -> reference)){
        depth++;
        n = (n -> parent);
    }

    for(size_t i = 0; i < depth; i++){
        printf("    ");
    }

    if(node == (print_context -> reference)){
        printf("S ");
    }
    else{
        t_avl_tree_dir dir = node_dir((node -> parent), node);
        switch(dir){
            case AVL_LEFT:{
                printf("L ");
                break;
            }
            case AVL_RIGHT:{
                printf("R ");
                break;
            }
            default:{
                printf("? ");
                break;
            }
        }
    }

    printf("|-> ");
    (print_context -> print)(node -> value, (print_context -> context));
    printf(" (%zu, %d)", (node -> height), node_get_balance_factor(node));
    printf("\n");
}

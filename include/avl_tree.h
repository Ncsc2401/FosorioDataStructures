#ifndef avl_TREE_H
#define avl_TREE_H

#include <stdlib.h>

typedef float t_data;

typedef enum e_avl_tree_dir{
    AVL_NULL,
    AVL_CURRENT,
    AVL_LEFT,
    AVL_RIGHT,
    AVL_PARENT,
    AVL_LEFT_MOST,
    AVL_RIGHT_MOST,
    AVL_SUCCESSOR,
    AVL_PREDECESSOR,
    AVL_ROOT
} t_avl_tree_dir;

typedef enum e_avl_tree_traverse{
    AVL_INORDER,
    AVL_POSTORDER,
    AVL_PREORDER
} t_avl_tree_traverse;

typedef struct s_avl_tree t_avl_tree;

t_avl_tree * avl_tree_create(int (*compare_function)(t_data, t_data));
int avl_tree_copy(const t_avl_tree * source, t_avl_tree_dir where, t_avl_tree * destiny, void (*destructor)(t_data));
int avl_tree_clear(t_avl_tree * tree, void (*destructor)(t_data));
int avl_tree_detach_subtree(t_avl_tree * tree, t_avl_tree_dir where, t_avl_tree * out, void (*destructor)(t_data));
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
int avl_tree_rotate(t_avl_tree * tree, t_avl_tree_dir where, t_avl_tree_dir dir);
int avl_tree_foreach(const t_avl_tree * tree, t_avl_tree_traverse traverse_method, t_avl_tree_dir from, void (*func)(t_data, void *), void * context);
int avl_tree_remove_subtree(t_avl_tree * tree, t_avl_tree_dir where, void (*destructor)(t_data));
int avl_tree_remove(t_avl_tree * tree, t_avl_tree_dir where, void (*destructor)(t_data));
int avl_tree_is_empty(const t_avl_tree * tree);
int avl_tree_get_depth(const t_avl_tree * tree, t_avl_tree_dir from, size_t * out);
int avl_tree_print(const t_avl_tree * tree, t_avl_tree_dir where, void (*print)(t_data, void *), void * context);

#endif
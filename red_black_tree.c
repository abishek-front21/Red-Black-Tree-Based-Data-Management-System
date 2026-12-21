#include <stdio.h>
#include <stdlib.h>
#include "red_black_tree.h"

/*
 * A shared NIL sentinel represents every missing child.
 * NIL is always black, matching the Red Black Tree definition.
 */
static tree_t nil_node;
static tree_t *NIL = &nil_node;

void initialize_tree(tree_t **root)
{
    NIL->color = BLACK;
    NIL->left = NIL;
    NIL->right = NIL;
    NIL->parent = NIL;
    *root = NIL;
}

static void left_rotate(tree_t **root, tree_t *x)
{
    tree_t *y = x->right;

    x->right = y->left;
    if (y->left != NIL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == NIL)
        *root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

static void right_rotate(tree_t **root, tree_t *y)
{
    tree_t *x = y->left;

    y->left = x->right;
    if (x->right != NIL)
        x->right->parent = y;

    x->parent = y->parent;

    if (y->parent == NIL)
        *root = x;
    else if (y == y->parent->right)
        y->parent->right = x;
    else
        y->parent->left = x;

    x->right = y;
    y->parent = x;
}

static tree_t *find_node(tree_t *root, data_t item)
{
    while (root != NIL && root->data != item)
    {
        if (item < root->data)
            root = root->left;
        else
            root = root->right;
    }
    return root;
}

int search(tree_t *root, data_t item)
{
    return find_node(root, item) != NIL ? SUCCESS : FAILURE;
}

static void insert_fixup(tree_t **root, tree_t *z)
{
    while (z->parent->color == RED)
    {
        if (z->parent == z->parent->parent->left)
        {
            tree_t *uncle = z->parent->parent->right;

            if (uncle->color == RED)
            {
                z->parent->color = BLACK;
                uncle->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->right)
                {
                    z = z->parent;
                    left_rotate(root, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                right_rotate(root, z->parent->parent);
            }
        }
        else
        {
            tree_t *uncle = z->parent->parent->left;

            if (uncle->color == RED)
            {
                z->parent->color = BLACK;
                uncle->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->left)
                {
                    z = z->parent;
                    right_rotate(root, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                left_rotate(root, z->parent->parent);
            }
        }
    }
    (*root)->color = BLACK;
}

int insert(tree_t **root, data_t item)
{
    tree_t *parent = NIL;
    tree_t *current = *root;
    tree_t *node;

    if (find_node(*root, item) != NIL)
        return FAILURE; /* Duplicate values are not inserted. */

    node = (tree_t *)malloc(sizeof(tree_t));
    if (node == NULL)
        return FAILURE;

    node->data = item;
    node->color = RED;
    node->left = NIL;
    node->right = NIL;

    while (current != NIL)
    {
        parent = current;
        if (item < current->data)
            current = current->left;
        else
            current = current->right;
    }

    node->parent = parent;
    if (parent == NIL)
        *root = node;
    else if (item < parent->data)
        parent->left = node;
    else
        parent->right = node;

    insert_fixup(root, node);
    return SUCCESS;
}

static tree_t *minimum_node(tree_t *node)
{
    while (node->left != NIL)
        node = node->left;
    return node;
}

static tree_t *maximum_node(tree_t *node)
{
    while (node->right != NIL)
        node = node->right;
    return node;
}

int find_minimum(tree_t **root, data_t *min)
{
    tree_t *node;

    if (root == NULL || *root == NIL || min == NULL)
        return FAILURE;

    node = minimum_node(*root);
    *min = node->data;
    return SUCCESS;
}

int find_maximum(tree_t **root, data_t *max)
{
    tree_t *node;

    if (root == NULL || *root == NIL || max == NULL)
        return FAILURE;

    node = maximum_node(*root);
    *max = node->data;
    return SUCCESS;
}

static void transplant(tree_t **root, tree_t *u, tree_t *v)
{
    if (u->parent == NIL)
        *root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;

    v->parent = u->parent;
}

static void delete_fixup(tree_t **root, tree_t *x)
{
    while (x != *root && x->color == BLACK)
    {
        if (x == x->parent->left)
        {
            tree_t *w = x->parent->right;

            if (w->color == RED)
            {
                w->color = BLACK;
                x->parent->color = RED;
                left_rotate(root, x->parent);
                w = x->parent->right;
            }

            if (w->left->color == BLACK && w->right->color == BLACK)
            {
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->right->color == BLACK)
                {
                    w->left->color = BLACK;
                    w->color = RED;
                    right_rotate(root, w);
                    w = x->parent->right;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                left_rotate(root, x->parent);
                x = *root;
            }
        }
        else
        {
            tree_t *w = x->parent->left;

            if (w->color == RED)
            {
                w->color = BLACK;
                x->parent->color = RED;
                right_rotate(root, x->parent);
                w = x->parent->left;
            }

            if (w->right->color == BLACK && w->left->color == BLACK)
            {
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->left->color == BLACK)
                {
                    w->right->color = BLACK;
                    w->color = RED;
                    left_rotate(root, w);
                    w = x->parent->left;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                right_rotate(root, x->parent);
                x = *root;
            }
        }
    }

    x->color = BLACK;
}

int delete(tree_t **root, data_t item)
{
    tree_t *z = find_node(*root, item);
    tree_t *y;
    tree_t *x;
    color_t original_color;

    if (z == NIL)
        return FAILURE;

    y = z;
    original_color = y->color;

    if (z->left == NIL)
    {
        x = z->right;
        transplant(root, z, z->right);
    }
    else if (z->right == NIL)
    {
        x = z->left;
        transplant(root, z, z->left);
    }
    else
    {
        y = minimum_node(z->right);
        original_color = y->color;
        x = y->right;

        if (y->parent == z)
            x->parent = y;
        else
        {
            transplant(root, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        transplant(root, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    free(z);

    if (original_color == BLACK)
        delete_fixup(root, x);

    NIL->parent = NIL;
    return SUCCESS;
}

int delete_minimum(tree_t **root)
{
    tree_t *node;

    if (*root == NIL)
        return FAILURE;

    node = minimum_node(*root);
    return delete(root, node->data);
}

int delete_maximum(tree_t **root)
{
    tree_t *node;

    if (*root == NIL)
        return FAILURE;

    node = maximum_node(*root);
    return delete(root, node->data);
}

static void display_sideways(tree_t *node, int level)
{
    int i;

    if (node == NIL)
        return;

    display_sideways(node->right, level + 1);

    for (i = 0; i < level; i++)
        printf("    ");

    printf("%d (%s)\n", node->data,
           node->color == RED ? "RED" : "BLACK");

    display_sideways(node->left, level + 1);
}

void display_tree(tree_t *root)
{
    if (root == NIL)
    {
        printf("Tree is empty.\n");
        return;
    }

    printf("\nTree displayed sideways (right subtree appears above):\n");
    display_sideways(root, 0);
    printf("\n");
}

static void destroy_nodes(tree_t *node)
{
    if (node == NIL)
        return;

    destroy_nodes(node->left);
    destroy_nodes(node->right);
    free(node);
}

void destroy_tree(tree_t **root)
{
    destroy_nodes(*root);
    *root = NIL;
    NIL->parent = NIL;
}

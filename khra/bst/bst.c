
#include "bst.h"

#include <stdlib.h>

struct bst_node *create_node(int value)
{
    struct bst_node *new_node = malloc(sizeof(struct bst_node));
    if (!new_node)
        return NULL;

    new_node->data = value;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

struct bst_node *add_node(struct bst_node *tree, int value)
{
    if (tree == NULL)
    {
        return create_node(value);
    }

    if (value < tree->data)
    {
        tree->left = add_node(tree->left, value);
    }
    else if (value > tree->data)
    {
        tree->right = add_node(tree->right, value);
    }

    return tree;
}

static struct bst_node *find_max(struct bst_node *tree)
{
    if (tree == NULL)
        return NULL;
    while (tree->right != NULL)
    {
        tree = tree->right;
    }
    return tree;
}

struct bst_node *delete_node(struct bst_node *tree, int value)
{
    if (tree == NULL)
        return NULL;

    if (value < tree->data)
    {
        tree->left = delete_node(tree->left, value);
    }
    else if (value > tree->data)
    {
        tree->right = delete_node(tree->right, value);
    }
    else
    {
        if (tree->left == NULL)
        {
            struct bst_node *temp = tree->right;
            free(tree);
            return temp;
        }
        else if (tree->right == NULL)
        {
            struct bst_node *temp = tree->left;
            free(tree);
            return temp;
        }

        struct bst_node *temp = find_max(tree->left);
        tree->data = temp->data;
        tree->left = delete_node(tree->left, temp->data);
    }

    return tree;
}

const struct bst_node *find(const struct bst_node *tree, int value)
{
    if (tree == NULL)
        return NULL;

    if (value == tree->data)
    {
        return tree;
    }
    else if (value < tree->data)
    {
        return find(tree->left, value);
    }
    else
    {
        return find(tree->right, value);
    }
}

void free_bst(struct bst_node *tree)
{
    if (tree == NULL)
        return;

    free_bst(tree->left);
    free_bst(tree->right);
    free(tree);
}

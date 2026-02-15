#include "binary_tree_dynamic.h"

#include <assert.h>
#include <err.h>
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>

size_t size(const struct binary_tree *tree)
{
    if (tree == NULL)
        return 0;
    return 1 + size(tree->left) + size(tree->right);
}

int height(const struct binary_tree *tree)
{
    if (tree == NULL)
        return -1;

    int left_height = height(tree->left);
    int right_height = height(tree->right);

    return 1 + (left_height > right_height ? left_height : right_height);
}

void dfs_print_prefix(const struct binary_tree *tree)
{
    if (tree == NULL)
        return;

    printf("%d ", tree->data);
    dfs_print_prefix(tree->left);
    dfs_print_prefix(tree->right);
}

void dfs_print_infix(const struct binary_tree *tree)
{
    if (tree == NULL)
        return;

    dfs_print_infix(tree->left);
    printf("%d ", tree->data);
    dfs_print_infix(tree->right);
}

void dfs_print_postfix(const struct binary_tree *tree)
{
    if (tree == NULL)
        return;

    dfs_print_postfix(tree->left);
    dfs_print_postfix(tree->right);
    printf("%d ", tree->data);
}

int is_perfect(const struct binary_tree *tree)
{
    if (tree == NULL)
        return 1;

    int left_height = height(tree->left);
    int right_height = height(tree->right);

    if (left_height != right_height)
        return 0;

    return is_perfect(tree->left) && is_perfect(tree->right);
}

static int is_complete_util(const struct binary_tree *tree, unsigned int index,
                            unsigned int node_count)
{
    if (tree == NULL)
        return 1;

    if (index >= node_count)
        return 0;

    return is_complete_util(tree->left, 2 * index + 1, node_count)
        && is_complete_util(tree->right, 2 * index + 2, node_count);
}

static unsigned int count_nodes(const struct binary_tree *tree)
{
    if (tree == NULL)
        return 0;
    return 1 + count_nodes(tree->left) + count_nodes(tree->right);
}

int is_complete(const struct binary_tree *tree)
{
    unsigned int node_count = count_nodes(tree);
    return is_complete_util(tree, 0, node_count);
}

int is_degenerate(const struct binary_tree *tree)
{
    if (tree == NULL)
        return 1;

    if (tree->left != NULL && tree->right != NULL)
        return 0;

    return is_degenerate(tree->left) && is_degenerate(tree->right);
}

int is_full(const struct binary_tree *tree)
{
    if (tree == NULL)
        return 1;

    if ((tree->left == NULL && tree->right == NULL)
        || (tree->left != NULL && tree->right != NULL))
        return is_full(tree->left) && is_full(tree->right);

    return 0;
}

static int is_bst_util(const struct binary_tree *tree, int min, int max,
                       int allow_equal_left)
{
    if (tree == NULL)
        return 1;

    if (tree->data < min || tree->data > max)
        return 0;
    if (allow_equal_left)
    {
        return is_bst_util(tree->left, min, tree->data, 1)
            && is_bst_util(tree->right, tree->data + 1, max, 0);
    }
    else
    {
        return is_bst_util(tree->left, min, tree->data - 1, 0)
            && is_bst_util(tree->right, tree->data + 1, max, 0);
    }
}

int is_bst(const struct binary_tree *tree)
{
    return is_bst_util(tree, INT_MIN, INT_MAX, 1);
}

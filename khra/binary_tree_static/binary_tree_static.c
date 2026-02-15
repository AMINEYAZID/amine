#include "binary_tree_static.h"

#include <stdio.h>

static size_t get_size_recursive(const struct binary_tree *tree, size_t index)
{
    if (index >= CAPACITY || tree->data[index] == NULL)
    {
        return 0;
    }

    return 1 + get_size_recursive(tree, 2 * index + 1)
        + get_size_recursive(tree, 2 * index + 2);
}

size_t size(const struct binary_tree *tree)
{
    if (tree == NULL || tree->data[0] == NULL)
    {
        return 0;
    }

    return get_size_recursive(tree, 0);
}

static int get_height_recursive(const struct binary_tree *tree, size_t index)
{
    if (index >= CAPACITY || tree->data[index] == NULL)
    {
        return -1;
    }

    int left_height = get_height_recursive(tree, 2 * index + 1);
    int right_height = get_height_recursive(tree, 2 * index + 2);

    return 1 + (left_height > right_height ? left_height : right_height);
}

int height(const struct binary_tree *tree)
{
    if (tree == NULL || tree->data[0] == NULL)
    {
        return -1;
    }

    return get_height_recursive(tree, 0);
}

static void dfs_prefix_recursive(const struct binary_tree *tree, size_t index)
{
    if (index >= CAPACITY || tree->data[index] == NULL)
    {
        return;
    }

    printf("%d ", tree->data[index]->val);
    dfs_prefix_recursive(tree, 2 * index + 1);
    dfs_prefix_recursive(tree, 2 * index + 2);
}

void dfs_print_prefix(const struct binary_tree *tree)
{
    if (tree == NULL || tree->data[0] == NULL)
    {
        return;
    }

    dfs_prefix_recursive(tree, 0);
}
void bfs_print(const struct binary_tree *tree)
{
    if (tree == NULL || tree->data[0] == NULL)
    {
        return;
    }

    size_t queue[CAPACITY];
    size_t front = 0;
    size_t rear = 0;
    size_t current_level_count = 1;
    size_t next_level_count = 0;
    int first_in_output = 1;

    queue[rear++] = 0;

    while (front < rear)
    {
        size_t current = queue[front++];
        current_level_count--;

        if (!first_in_output)
            printf(" ");
        printf("%d", tree->data[current]->val);
        first_in_output = 0;

        size_t left = 2 * current + 1;
        size_t right = 2 * current + 2;

        if (left < CAPACITY && tree->data[left] != NULL)
        {
            queue[rear++] = left;
            next_level_count++;
        }
        if (right < CAPACITY && tree->data[right] != NULL)
        {
            queue[rear++] = right;
            next_level_count++;
        }

        if (current_level_count == 0 && front < rear)
        {
            printf(" | ");
            current_level_count = next_level_count;
            next_level_count = 0;
            first_in_output = 1;
        }
    }

    printf(" ");
}
int is_complete(const struct binary_tree *tree)
{
    if (tree == NULL || tree->data[0] == NULL)
    {
        return 1;
    }

    int found_null = 0;

    for (size_t i = 0; i <= tree->max_index; i++)
    {
        if (tree->data[i] == NULL)
        {
            found_null = 1;
        }
        else if (found_null)
        {
            return 0;
        }
    }

    return 1;
}

int is_perfect(const struct binary_tree *tree)
{
    if (tree == NULL)
    {
        return 0;
    }

    int tree_height = height(tree);

    if (tree_height == -1)
    {
        return 1;
    }

    size_t expected_nodes = (1U << (tree_height + 1)) - 1;
    size_t actual_nodes = size(tree);

    return expected_nodes == actual_nodes;
}

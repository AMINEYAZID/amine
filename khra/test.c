#include "list.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

struct list *list_prepend(struct list *list, const void *value, size_t data_size)
{
    struct list *new_node = malloc(sizeof(struct list));
    if (!new_node)
        return NULL;
    
    new_node->data = malloc(data_size);
    if (!new_node->data) {
        free(new_node);
        return NULL;
    }
    
    memcpy(new_node->data, value, data_size);
    
    new_node->next = list;
    
    return new_node;
}

size_t list_length(struct list *list)
{
    size_t length = 0;
    struct list *current = list;
    
    while (current != NULL) {
        length++;
        current = current->next;
    }
    
    return length;
}

void list_destroy(struct list *list)
{
    struct list *current = list;
    struct list *next;
    
    while (current != NULL) {
        next = current->next;
        free(current->data);  
        free(current);        
        current = next;
    }
}

#include "hash_map.h"
#include "hash.h"       
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

struct hash_map *hash_map_init(size_t size)
{
    struct hash_map *hash_map = malloc(sizeof(struct hash_map));
    if (!hash_map)
        return NULL;
    
    hash_map->data = calloc(size, sizeof(struct pair_list *));
    if (!hash_map->data) {
        free(hash_map);
        return NULL;
    }
    
    hash_map->size = size;
    return hash_map;
}

bool hash_map_insert(struct hash_map *hash_map, const char *key, char *value, bool *updated)
{
    if (!hash_map || !key)
        return false;
    
    size_t hash_val = hash(key);
    size_t index = hash_val % hash_map->size;
    
    struct pair_list *current = hash_map->data[index];
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            current->value = value;
            if (updated != NULL)
                *updated = true;
            return true;
        }
        current = current->next;
    }
    
    struct pair_list *new_pair = malloc(sizeof(struct pair_list));
    if (!new_pair)
        return false;
    
    new_pair->key = key;
    new_pair->value = value;
    
    new_pair->next = hash_map->data[index];
    hash_map->data[index] = new_pair;
    
    if (updated != NULL)
        *updated = false;
    
    return true;
}

void hash_map_free(struct hash_map *hash_map)
{
    if (!hash_map)
        return;
    
    for (size_t i = 0; i < hash_map->size; i++) {
        struct pair_list *current = hash_map->data[i];
        while (current != NULL) {
            struct pair_list *next = current->next;
            free(current);
            current = next;
        }
    }
    
    free(hash_map->data);
    free(hash_map);
}

void hash_map_dump(struct hash_map *hash_map)
{
    if (!hash_map)
        return;
    
    for (size_t i = 0; i < hash_map->size; i++) {
        struct pair_list *current = hash_map->data[i];
        if (current == NULL)
            continue;
        
        printf("%s: %s", current->key, current->value);
        current = current->next;
        
        while (current != NULL) {
            printf(", %s: %s", current->key, current->value);
            current = current->next;
        }
        
        printf("\n");
    }
}

const char *hash_map_get(const struct hash_map *hash_map, const char *key)
{
    if (!hash_map || !key)
        return NULL;
    
    size_t hash_val = hash(key);
    size_t index = hash_val % hash_map->size;
    
    struct pair_list *current = hash_map->data[index];
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }
    
    return NULL;
}

bool hash_map_remove(struct hash_map *hash_map, const char *key)
{
    if (!hash_map || !key)
        return false;
    
    size_t hash_val = hash(key);
    size_t index = hash_val % hash_map->size;
    
    struct pair_list *current = hash_map->data[index];
    struct pair_list *prev = NULL;
    
    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            if (prev == NULL) {
                hash_map->data[index] = current->next;
            } else {
                prev->next = current->next;
            }
            
            free(current);  
            return true;
        }
        prev = current;
        current = current->next;
    }
    
    return false;   
}



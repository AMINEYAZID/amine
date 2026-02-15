#ifndef MACRO_VECTOR_H
#define MACRO_VECTOR_H

#include <assert.h>
#include <err.h>
#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define DECL_VECTOR_STRUCT(Name, Type)                                         \
    struct Name                                                                \
    {                                                                          \
        Type *data;                                                            \
        size_t size;                                                           \
        size_t capacity;                                                       \
    }

#define DECL_VECTOR_INIT(Name, Type)                                           \
    static inline void Name##_init(struct Name *vector)                        \
    {                                                                          \
        vector->data = NULL;                                                   \
        vector->size = 0;                                                      \
        vector->capacity = 0;                                                  \
    }

#define DECL_VECTOR_FREE(Name, Type)                                           \
    static inline void Name##_free(struct Name *vector)                        \
    {                                                                          \
        free(vector->data);                                                    \
        vector->data = NULL;                                                   \
        vector->size = 0;                                                      \
        vector->capacity = 0;                                                  \
    }

#define DECL_VECTOR_SIZE(Name, Type)                                           \
    static inline size_t Name##_size(const struct Name *vector)                \
    {                                                                          \
        return vector->size;                                                   \
    }

#define DECL_VECTOR_INSERT(Name, Type)                                         \
    static inline bool Name##_insert(struct Name *vector, size_t pos,          \
                                     Type element)                             \
    {                                                                          \
        if (vector->size >= vector->capacity)                                  \
        {                                                                      \
            size_t new_capacity =                                              \
                vector->capacity == 0 ? 1 : vector->capacity * 2;              \
            Type *new_data =                                                   \
                realloc(vector->data, new_capacity * sizeof(Type));            \
            if (!new_data)                                                     \
                return false;                                                  \
            vector->data = new_data;                                           \
            vector->capacity = new_capacity;                                   \
        }                                                                      \
                                                                               \
        if (pos < vector->size)                                                \
        {                                                                      \
            memmove(&vector->data[pos + 1], &vector->data[pos],                \
                    (vector->size - pos) * sizeof(Type));                      \
        }                                                                      \
                                                                               \
        vector->data[pos] = element;                                           \
        vector->size++;                                                        \
        return true;                                                           \
    }

#define DECL_VECTOR_PUSH_BACK(Name, Type)                                      \
    static inline bool Name##_push_back(struct Name *vector, Type element)     \
    {                                                                          \
        return Name##_insert(vector, vector->size, element);                   \
    }

#define DECL_VECTOR_REMOVE(Name, Type)                                         \
    static inline bool Name##_remove(struct Name *vector, size_t pos)          \
    {                                                                          \
        if (pos >= vector->size)                                               \
            return false;                                                      \
                                                                               \
        if (pos < vector->size - 1)                                            \
        {                                                                      \
            memmove(&vector->data[pos], &vector->data[pos + 1],                \
                    (vector->size - pos - 1) * sizeof(Type));                  \
        }                                                                      \
                                                                               \
        vector->size--;                                                        \
                                                                               \
        if (vector->size <= vector->capacity / 4 && vector->capacity > 1)      \
        {                                                                      \
            size_t new_capacity = vector->capacity / 2;                        \
            Type *new_data =                                                   \
                realloc(vector->data, new_capacity * sizeof(Type));            \
            if (new_data)                                                      \
            {                                                                  \
                vector->data = new_data;                                       \
                vector->capacity = new_capacity;                               \
            }                                                                  \
        }                                                                      \
                                                                               \
        return true;                                                           \
    }

#define DECL_VECTOR_GET(Name, Type)                                            \
    static inline Type Name##_get(struct Name *vector, size_t pos)             \
    {                                                                          \
        return vector->data[pos];                                              \
    }

#define DECL_VECTOR(Name, Type)                                                \
    DECL_VECTOR_STRUCT(Name, Type);                                            \
    DECL_VECTOR_INIT(Name, Type)                                               \
    DECL_VECTOR_FREE(Name, Type)                                               \
    DECL_VECTOR_SIZE(Name, Type)                                               \
    DECL_VECTOR_INSERT(Name, Type)                                             \
    DECL_VECTOR_PUSH_BACK(Name, Type)                                          \
    DECL_VECTOR_REMOVE(Name, Type)                                             \
    DECL_VECTOR_GET(Name, Type)

#endif /* !  MACRO_VECTOR_H */

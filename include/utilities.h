#ifndef UTILITIES_H
#define UTILITIES_H

#include <stdlib.h>
#include <assert.h>
#include <stdarg.h>

#define DA_INIT_CAP 256

#define da_reserve(da, expected_capacity)                                              \
    do {                                                                                   \
        if ((expected_capacity) > (da)->capacity) {                                        \
            if ((da)->capacity == 0) {                                                     \
                (da)->capacity = DA_INIT_CAP;                                          \
            }                                                                              \
            while ((expected_capacity) > (da)->capacity) {                                 \
                (da)->capacity *= 2;                                                       \
            }                                                                              \
            (da)->items = realloc((da)->items, (da)->capacity * sizeof(*(da)->items)); \
            assert((da)->items != NULL && "Buy more RAM lol");                         \
        }                                                                                  \
    } while (0)

// Append an item to a dynamic array
#define da_append(da, item)                \
    do {                                       \
        da_reserve((da), (da)->count + 1); \
        (da)->items[(da)->count++] = (item);   \
    } while (0)

#define da_free(da) free((da).items)

#define da_foreach(Type, it, da) for(Type *it = (da)->items; it < (da)->items + (da)->count; ++it)

#define assertf(cond, ...) doot_assert(cond, __FILE__, __LINE__, __func__, __VA_ARGS__)
void doot_assert(int cond, const char *file, int line, const char *func, const char *msg, ...);

const char *temp_sprintf(const char *fmt, ...);
void *temp_alloc(size_t size);
void temp_reset();

#endif

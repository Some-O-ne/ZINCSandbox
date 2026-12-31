#ifndef ARRAY_H
#define ARRAY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
/*
PSA to all users of src/array.h:
YOU CANNOT CREATE ARRAYS THAT CONTAIN ELEMENTS OF MORE THAN 8 BYTES (MAX
DOUBLE/LONG, 64-BIT).
ONLY GIVE VARIABLES TO THE ARRAY METHODS, OR THE ARRAY PARAMETER CAN GET DOUBLE
EVALUATED.
however, the element parameter of array_push can be any expression, as it is
only evaluated once
*/

typedef size_t __array_size_t;

struct __array_shadow_data {
    bool usesHeap;
    __array_size_t capacity;
    __array_size_t size;
};

#define array(name) *name

void *__array_new(__array_size_t initial, __array_size_t capacity);
#define array_new(T, initial) __array_new(sizeof(T) * initial, initial)
#define __array_base(arr) ((struct __array_shadow_data *) arr - 1)

#define array_capacity(arr) (__array_base(arr)->capacity)
#define array_size(arr)     (__array_base(arr)->size)

#define array_free(arr) do { if (arr && __array_base(arr)->usesHeap ) { \
    free(__array_base(arr));                                            \
    arr = NULL;                                                         \
} } while (0)

#define make_static_array(cap, siz, T, ...)     \
    &((struct {                                 \
        struct __array_shadow_data shadow_data; \
        T data[cap];                            \
    }) {                                        \
        .shadow_data = {                        \
            .size = (siz),                      \
            .capacity = (cap)                   \
        },                                      \
        .data = { __VA_ARGS__ }                 \
    }.data[0])

#define array_reserve(arr, T, n) do { if (arr && __array_base(arr)->usesHeap) {\
    arr = (T *) (1 + (struct __array_shadow_data *) realloc(__array_base(arr), \
        sizeof(struct __array_shadow_data) + sizeof(T) * n));                  \
    /* i hope this doesn't fuck up ^^^^^ */                                    \
    array_capacity(arr) = n;                                                   \
    if (array_capacity(arr) < array_size(arr)) {                               \
        array_size(arr) = array_capacity(arr);                                 \
    }                                                                          \
} } while (0)

#define array_shrink_to_fit(arr, T) do { if (arr && __array_base(arr)->usesHeap) { \
    arr = (T *) (1 + (struct __array_shadow_data *) realloc(__array_base(arr),     \
        sizeof(struct __array_shadow_data) + sizeof(T) * array_size(arr)));        \
    /* i hope this doesn't fuck up ^^^^^ */                                        \
    array_capacity(arr) = array_size(arr);                                         \
} } while (0)

#define array_clear(arr) do { if (arr) { array_size(arr) = 0; } } while (0)


#define array_push(arr, T, element) do { if (arr) {                              \
    __array_size_t __array_size = array_size(arr);                               \
    if (__array_size == array_capacity(arr) ) {                                  \
        if (__array_base(arr)->usesHeap == 1) {                                  \
             arr = (T *) (1 + (struct __array_shadow_data *) realloc(            \
             __array_base(arr), sizeof(struct __array_shadow_data) + sizeof(T)   \
             * (__array_size << 1)));                                            \
        }                                                                        \
        else {                                                                   \
            T* temp = arr;                                                       \
            arr = (T *) (1 + (struct __array_shadow_data *) malloc(              \
            sizeof(struct __array_shadow_data) + sizeof(T)                       \
             * (__array_size << 1)));                                            \
            memcpy(__array_base(arr), __array_base(temp),                        \
             sizeof(struct __array_shadow_data) + sizeof(T) * (__array_size));   \
            __array_base(arr)->usesHeap=1;                                       \
        }                                                                        \
        array_capacity(arr) = __array_size << 1;                                 \
    }                                                                            \
    arr[__array_size] = element;                                                 \
    array_size(arr) = __array_size + 1;                                          \
} } while (0)

#define array_pop(arr, dest) do { if (arr && array_size(arr)) {  \
    array_size(arr) = array_size(arr) - 1;                       \
    dest = arr[array_size(arr)];                                 \
} } while (0)

#endif/*ARRAY_H*/

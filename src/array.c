#include <array.h>
void *__array_new(__array_size_t initial, __array_size_t capacity)
{
    struct __array_shadow_data *data =
        malloc(sizeof(struct __array_shadow_data) + initial);
    data->capacity = capacity;
    data->size = 0;
    return data + 1;
}
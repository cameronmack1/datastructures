#ifndef DS_VECTOR_H
#define DS_VECTOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdlib.h>

struct ds_vector{
    void* data;
    size_t size;
    size_t capacity;
};


#ifdef __cplusplus
}
#endif

#endif

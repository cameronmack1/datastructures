#ifndef DS_VECTOR_H
#define DS_VECTOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdlib.h>

// define as incomplete type in the .h file, so the inner workings cannot
// be directly accessed (encapsulation)
typedef struct ds_vector ds_vector_t;

// function pointer for destroy_with
typedef void (*ds_free_fn)(void *element);

// create and destroy
void ds_vector_destroy(ds_vector_t *vec);
void ds_vector_destroy_with(ds_vector_t *vec, ds_free_fn free_fn);
ds_vector_t *ds_vector_create(size_t element_size);

// basic operations
bool ds_vector_push(ds_vector_t *vec, const void *element);
bool ds_vector_pop(ds_vector_t *vec, void *out);
bool ds_vector_get(const ds_vector_t *vec, size_t index, void *out);
bool ds_vector_set(ds_vector_t *vec, size_t index, const void *element);
bool ds_vector_insert(ds_vector_t *vec, size_t index, const void *element);
bool ds_vector_remove(ds_vector_t *vec, size_t index);
bool ds_vector_remove_with(ds_vector_t *vec, size_t index, ds_free_fn free_fn);

// utility functions
size_t ds_vector_size(const ds_vector_t *vec);
size_t ds_vector_capacity(const ds_vector_t *vec);
bool ds_vector_empty(const ds_vector_t *vec);

#ifdef __cplusplus
}
#endif

#endif

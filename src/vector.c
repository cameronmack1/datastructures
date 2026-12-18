#include <ds/vector.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define DS_VECTOR_INIT_CAPACITY 8

struct ds_vector {
  void *data;
  size_t size;
  size_t capacity;
  size_t element_size;
};

ds_vector_t *ds_vector_create(size_t element_size) {
  // no 0 size elements
  if (element_size == 0)
    return NULL;

  // malloc the vector struct
  ds_vector_t *vec = malloc(sizeof(*vec));
  // return null if fail
  if (!vec)
    return NULL;

  // malloc initial data
  vec->data = malloc(element_size * DS_VECTOR_INIT_CAPACITY);
  // free vec and return if fail
  if (!vec->data) {
    free(vec);
    return NULL;
  }

  // iniitalize the values
  vec->size = 0;
  vec->capacity = DS_VECTOR_INIT_CAPACITY;
  vec->element_size = element_size;

  return vec;
}

bool ds_vector_push(ds_vector_t *vec, const void *element) {
  // if the vector or the element are null, return false
  if (!vec || !element)
    return false;

  // check if the vector is at maximum capacity
  if (vec->size == vec->capacity) {
    // grow the vector
    // check if new capacity > SIZE_MAX/element_size
    // to prevent integer overflow
    if (vec->capacity > SIZE_MAX / vec->element_size / 2)
      return false;

    ds_vector_t *tmp_data = realloc(vec->data, vec->capacity * vec->element_size * 2);

    if(!tmp_data)
        return false;

    vec->data = tmp_data;
    vec->capacity *= 2;
  }
  // copy the element into the end of the data and increment
  memcpy(vec->data + (vec->size * vec->element_size), element,
         vec->element_size);
  vec->size++;
  return true;
}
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

void ds_vector_destroy_with(ds_vector_t *vec, ds_free_fn free_fn) {
  if (vec == NULL)
    return;

  // free each element using the free_fn, as long as data and the function arent
  // null
  if (free_fn != NULL && vec->data != NULL) {
    for (size_t i = 0; i < vec->size; i++) {
      void *elem = (unsigned char *)vec->data + (i * vec->element_size);
      free_fn(elem);
    }
  }

  // free data and the vector
  free(vec->data);
  free(vec);
}

void ds_vector_destroy(ds_vector_t *vec) {
  if (vec == NULL)
    return;
  free(vec->data);
  free(vec);
}

static bool ds_vector_grow(ds_vector_t *vec) {
  // grow the vector
  // check if new capacity > SIZE_MAX/element_size
  // to prevent integer overflow
  if (vec->capacity > SIZE_MAX / vec->element_size / 2)
    return false;

  size_t capacity = (vec->capacity == 0) ? 1 : vec->capacity * 2;

  // realloc to new array
  void *tmp_data = realloc(vec->data, capacity * vec->element_size);
  // return false if realloc fails
  if (tmp_data == NULL)
    return false;

  // update
  vec->data = tmp_data;
  vec->capacity = capacity;
  return true;
}

bool ds_vector_push(ds_vector_t *vec, const void *element) {
  // if the vector or the element are null, return false
  if (vec == NULL || element == NULL)
    return false;

  // check if the vector is at maximum capacity
  if (vec->size == vec->capacity) {
    if (!ds_vector_grow(vec))
      return false;
  }
  // copy the element into the end of the data and increment
  memcpy((unsigned char *)vec->data + (vec->size * vec->element_size), element,
         vec->element_size);
  vec->size++;
  return true;
}

bool ds_vector_pop(ds_vector_t *vec, void *out) {
  // null and validity checks
  if (vec == NULL || vec->data == NULL || vec->size == 0)
    return false;

  // decrement size first, so the calculation results in the start of the
  // element in memory
  vec->size--;
  if (out != NULL) {
    const unsigned char *src =
        (const unsigned char *)vec->data + (vec->size) * vec->element_size;
    memcpy(out, src, vec->element_size);
  }
  return true;
}

bool ds_vector_get(const ds_vector_t *vec, size_t index, void *out) {
  // null and validity checks
  if (vec == NULL || vec->data == NULL || index >= vec->size || out == NULL)
    return false;

  const unsigned char *src =
      (const unsigned char *)vec->data + (index * vec->element_size);
  memcpy(out, src, vec->element_size);
  return true;
}

bool ds_vector_set(ds_vector_t *vec, size_t index, const void *element) {
  // null and validity checks
  if (vec == NULL || vec->data == NULL || index >= vec->size || element == NULL)
    return false;

  unsigned char *dest =
      (unsigned char *)vec->data + (index * vec->element_size);
  // use memmove over memcpy in case user tries to set an element to itself
  memmove(dest, element, vec->element_size);
  return true;
}

bool ds_vector_insert(ds_vector_t *vec, size_t index, const void *element) {
  // null and validity checks
  if (vec == NULL || vec->data == NULL || index > vec->size || element == NULL)
    return false;

  // if adding to the end, fall back to push
  if (index == vec->size)
    return ds_vector_push(vec, element);

  // grow if vector is full
  if (vec->size == vec->capacity) {
    // return false if vector failed to grow
    if (!ds_vector_grow(vec))
      return false;
  }

  // create src and dest pointers for memmove
  unsigned char *src = (unsigned char *)vec->data + (index * vec->element_size);
  unsigned char *dest = src + vec->element_size;

  // how much memory to move
  size_t size = vec->size - index;
  memmove(dest, src, size * vec->element_size);

  // insert the element
  memmove(src, element, vec->element_size);

  // increment the size
  vec->size++;
  return true;
}

bool ds_vector_remove(ds_vector_t *vec, size_t index) {
  // null and validity checks
  if (vec == NULL || vec->data == NULL || index >= vec->size)
    return false;

  // if removing from the end, only decrement size
  if (index == vec->size - 1) {
    vec->size--;
    return true;
  }

  // create src and dest pointers for memmove
  unsigned char *dest =
      (unsigned char *)vec->data + (index * vec->element_size);
  unsigned char *src = dest + vec->element_size;

  // how much memory to move
  size_t size = vec->size - index - 1;
  memmove(dest, src, size * vec->element_size);

  // decrement the size
  vec->size--;
  return true;
}

bool ds_vector_remove_with(ds_vector_t *vec, size_t index, ds_free_fn free_fn) {
  // null and validity checks
  if (vec == NULL || vec->data == NULL || index >= vec->size)
    return false;

  // create dest pointer
  unsigned char *dest =
      (unsigned char *)vec->data + (index * vec->element_size);

  // free the element we are deleting
  if (free_fn != NULL)
    free_fn(dest);

  // only memmove if we are not removing from the end
  if (index != vec->size - 1) {
    // create src pointer
    unsigned char *src = dest + vec->element_size;

    // how much memory to move
    size_t size = vec->size - index - 1;
    memmove(dest, src, size * vec->element_size);
  }

  // decrement the size
  vec->size--;
  return true;
}

size_t ds_vector_size(const ds_vector_t *vec) {
  if (vec == NULL)
    return 0;
  return vec->size;
}

size_t ds_vector_capacity(const ds_vector_t *vec) {
  if (vec == NULL)
    return 0;
  return vec->capacity;
}

bool ds_vector_empty(const ds_vector_t *vec) {
  if (vec == NULL)
    return true;
  return vec->size == 0;
}

bool ds_vector_reserve(ds_vector_t *vec, size_t capacity){
  // null and validity checks
  if(vec == NULL || capacity < vec->capacity || capacity > SIZE_MAX / vec->element_size / 2) 
    return false;

  // realloc to new array
  void *tmp_data = realloc(vec->data, capacity * vec->element_size);
  // return false if realloc fails
  if (tmp_data == NULL)
    return false;

  // update
  vec->data = tmp_data;
  vec->capacity = capacity;
  return true;
}
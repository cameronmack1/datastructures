#include <stdbool.h>
#include <stdlib.h>
#include <ds/vector.h>

#define DS_VECTOR_INIT_CAPACITY 8

struct ds_vector{
    void* data;
    size_t size;
    size_t capacity;
    size_t element_size;
};

ds_vector_t* ds_vector_create(size_t element_size){
    // no 0 size elements
    if(element_size == 0) return NULL;

    // malloc the vector struct
    ds_vector_t* vec = malloc(sizeof(*vec));
    // return null if fail
    if(!vec) return NULL;

    // malloc initial data
    vec->data = malloc(element_size * DS_VECTOR_INIT_CAPACITY);
    // free vec and return if fail
    if(!vec->data){
        free(vec);
        return NULL;
    }

    // iniitalize the values
    vec->size = 0;
    vec->capacity = DS_VECTOR_INIT_CAPACITY;
    vec->element_size = element_size;

    return vec;
}
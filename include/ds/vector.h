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


#ifdef __cplusplus
}
#endif

#endif

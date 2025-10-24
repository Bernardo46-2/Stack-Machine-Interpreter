#ifndef _UTILS_H_
#define _UTILS_H_

#include <stdlib.h>
#include <string.h>

typedef short int16_t;
typedef int int32_t;
typedef long int64_t;

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;

void* vec_pop(void* vec, size_t* len, size_t val_size);
int vec_push(void* vec, size_t* len, size_t* cap, size_t val_size, void* value);

#endif

#ifndef _UTILS_H_
#define _UTILS_H_

#include <stdlib.h>
#include <string.h>

#define DEFAULT_BUFFER_SIZE 128

typedef short int16_t;
typedef int int32_t;
typedef long int64_t;

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;

void* vec_push(void* vec, size_t* len, size_t* cap, size_t val_size, void* value);
void* vec_pop(void* vec, size_t* len, size_t val_size);
int sstreq(char* s1, char* s2);
int is_space(char c);
int is_number(char c);
int is_letter(char c);
int all(int (*p)(char), char* s);

#endif

#include "../include/utils.h"

void* vec_push(void* vec, size_t* len, size_t* size, size_t val_size, void* value) {
    if(*len + 1 > *size) {
        void* new_vec = malloc(*size * 2 * val_size);
        if(new_vec == NULL) return NULL;
        
        memcpy(new_vec, vec, *len * val_size);
        free(vec);
        vec = new_vec;
        (*size) *= 2;
    }

    uint8_t* src = (uint8_t*)value;
    uint8_t* dst = (uint8_t*)vec + *len * val_size;
    while(val_size--)
        *dst++ = *src++;
    (*len)++;
    
    return vec;
}

#include <stdio.h>

void* vec_pop(void* vec, size_t* len, size_t val_size) {
    if(*len == 0) return NULL;

    void* value = vec + (*len-1) * val_size;
    (*len)--;
    
    return value;
}

int sstreq(char* s1, char* s2) {
    while(*s1 && *s2) {
        if(is_space(*s1) && is_space(*s2)) return 1;
        if(*s1 != *s2) return 0;
        
        s1++;
        s2++;
    }

    return !*s1 && !*s2;
}

inline int is_space(char c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

inline int is_number(char c) {
    return '0' <= c && c <= '9';
}

inline int is_letter(char c) {
    return ('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z') || c == '_';
}

int all(int (*p)(char), char* s) {
    while(*s) {
        if(!p(*s)) return 0;
        s++;
    }
    return 1;
}

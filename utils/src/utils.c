#include "../include/utils.h"

int vec_push(void* vec, size_t* len, size_t* size, size_t val_size, void* value) {
    if(len + 1 > size) {
        void* new_vec = malloc(*size * 2 * val_size);
        if(new_vec == NULL) return 1;
        
        memcpy(new_vec, vec, *len * val_size);
        free(vec);
        vec = new_vec;
        (*size) *= 2;
    }

    uint8_t* src = (uint8_t*)value;
    uint8_t* dst = (uint8_t*)(vec + (*len+1) * val_size);
    while(val_size--) *dst++ = *src++;
    (*len)++;
    
    return 0;
}

void* vec_pop(void* vec, size_t* len, size_t val_size) {
    if(*len == 0) return NULL;

    void* value = vec + *len * val_size;
    (*len)--;
    
    return value;
}

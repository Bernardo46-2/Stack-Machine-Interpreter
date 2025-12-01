#ifndef _VM_H_
#define _VM_H_

#include <stdlib.h>

#include "../../utils/include/utils.h"
#include "../../inst/include/inst.h"
#include "../include/error.h"

#define VM_DEFAULT_STACK_SIZE 8
#define VM_DEFAULT_MEM_SIZE   8
#define VM_DEFAULT_LBLS_SIZE  8

typedef struct {
    char* addr;
    int32_t value;
} heap_entry;

typedef struct {
    error_t status;
    
    int32_t pc;
    
    int32_t* stack;
    heap_entry** heap;
    char** labels;

    size_t stack_cap;
    size_t heap_cap;
    size_t labels_cap;
    
    size_t stack_len;
    size_t heap_len;
    size_t labels_len;
} vm_t;


vm_t* vm_new();
void vm_delete(vm_t* vm);
heap_entry* vm_search_heap(vm_t* vm, char* addr);
int vm_run(vm_t* vm, inst_t** insts, size_t insts_len);

#endif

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
    error_t status;
    
    size_t pc;
    
    int32_t* stack;
    int32_t* mem;
    char** lables;

    size_t stack_cap;
    size_t mem_cap;
    size_t lables_cap;
    
    size_t stack_len;
    size_t mem_len;
    size_t lables_len;
} vm_t;

vm_t* vm_new();
void vm_delete(vm_t* vm);
int vm_run(vm_t* vm, inst_t** insts, size_t insts_len);

#endif

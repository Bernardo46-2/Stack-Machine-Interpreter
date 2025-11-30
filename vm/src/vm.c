#include "../include/vm.h"
#include "../include/error.h"
#include "../include/handlers.h"

#include <stdio.h>

vm_t* vm_new() {
    vm_t* vm = (vm_t*)malloc(sizeof(vm_t));

    *vm = (vm_t) {
        .status = (error_t) { .type = NO_ERR },
        
        .pc = 0,
            
        .stack = (int32_t*)malloc(VM_DEFAULT_STACK_SIZE * sizeof(int32_t)),
        .mem = (int32_t*)malloc(VM_DEFAULT_MEM_SIZE * sizeof(int32_t)),
        .lables = (char**)malloc(VM_DEFAULT_LBLS_SIZE * sizeof(char*)),
        
        .stack_cap = VM_DEFAULT_STACK_SIZE,
        .mem_cap = VM_DEFAULT_MEM_SIZE,
        .lables_cap = VM_DEFAULT_LBLS_SIZE,
            
        .stack_len = 0,
        .mem_len = 0,
        .lables_len = 0
    };

    return vm;
}

void vm_delete(vm_t* vm) {
    free(vm->stack);
    free(vm->mem);
    for(size_t i = 0; i < vm->lables_len; i++)
        free(vm->lables[i]);
    free(vm->lables);
    free(vm);
}

static int32_t (*insts_handlers[26])(vm_t*, inst_t*) = {
    push_h,
    pop_h,
    add_h,
    sub_h,
    mul_h,
    div_h,
    mod_h,
    neg_h,
    
    store_h,
    load_h,
    
    jmp_h,
    jz_h,
    jnz_h,
    halt_h,
    
    eq_h,
    neq_h,
    lt_h,
    gt_h,
    le_h,
    ge_h,
    
    call_h,
    ret_h,
    print_h,
    read_h,

    label_h,
    uhh_h,
};

int vm_run(vm_t* vm, inst_t** insts, size_t insts_len) {
    int halt = 0;
    
    while(!halt && vm->status.type == NO_ERR && vm->pc < insts_len) {
#ifdef DEBUG
        printf("running inst: %zu\n", vm->pc);
#endif
        
        insts_handlers[insts[vm->pc]->type](vm, insts[vm->pc]);
        halt = insts[vm->pc]->type == HALT;

#ifdef DEBUG
        printf("finished inst: %zu\n", vm->pc);
        printf("\n");
#endif
        
        vm->pc++;
    }

    if(vm->status.type != NO_ERR)
        printf("ERROR: %s at line: %zu\n", error_messages[vm->status.type], vm->status.line+1);
    
    return vm->status.type;
}

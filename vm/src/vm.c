#include "../include/vm.h"
#include "../include/error.h"
#include "../include/handlers.h"

vm_t* vm_new() {
    vm_t* vm = (vm_t*)malloc(sizeof(vm_t));

    *vm = (vm_t) {
        .status = 0,
        .error = (error_t) {},
        
        .pc = 0,
            
        .stack = (int8_t*)malloc(VM_DEFAULT_STACK_SIZE * sizeof(int8_t)),
        .mem = (int8_t*)malloc(VM_DEFAULT_MEM_SIZE * sizeof(int8_t)),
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

static size_t (*insts_handlers[24])(vm_t*, inst_t*) = {
    push_h,
    pop_h,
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
    read_h
};

int vm_run(vm_t* vm, inst_t** insts) {
    while(insts[vm->pc]->type != HALT) {
        insts_handlers[insts[vm->pc]->type](vm, insts[vm->pc]);
        
        if(vm->status != 0)
            break;
        
        vm->pc++;
    }

    // TODO: print peut-être le message d'erreur
    // - le faire ici ou après le retour de la fonction
    
    return vm->status;
}

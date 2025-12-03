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
        .heap = (heap_entry**)malloc(VM_DEFAULT_MEM_SIZE * sizeof(heap_entry*)),
        .labels = (char**)malloc(VM_DEFAULT_LBLS_SIZE * sizeof(char*)),
        
        .stack_cap = VM_DEFAULT_STACK_SIZE,
        .heap_cap = VM_DEFAULT_MEM_SIZE,
        .labels_cap = VM_DEFAULT_LBLS_SIZE,
            
        .stack_len = 0,
        .heap_len = 0,
        .labels_len = 0
    };

    return vm;
}

void vm_delete(vm_t* vm) {
    free(vm->stack);
    for(size_t i = 0; i < vm->labels_len; i++)
        free(vm->heap[i]);
    free(vm->heap);
    for(size_t i = 0; i < vm->labels_len; i++)
        free(vm->labels[i]);
    free(vm->labels);
    free(vm);
}

static int32_t (*insts_handlers[27])(vm_t*, inst_t*) = {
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
    printc_h,
    read_h,

    label_h,
    uhh_h,
};

heap_entry* vm_search_heap(vm_t* vm, char* addr) {
    for(size_t i = 0; i < vm->heap_len; i++)
        if(strcmp(vm->heap[i]->addr, addr) == 0)
            return vm->heap[i];
    return NULL;
}

int vm_run(vm_t* vm, inst_t** insts, size_t insts_len) {
    int halt = 0;
    tty = fopen("/dev/tty", "r");
    if (!tty) {
        perror("fopen");
        exit(1);
    }
    
    while(!halt && vm->status.type == NO_ERR && vm->pc < insts_len) {
#ifdef DEBUG
        printf("running inst: %d\n", vm->pc);
#endif
        
        halt = insts[vm->pc]->type == HALT;
        insts_handlers[insts[vm->pc]->type](vm, insts[vm->pc]);
            
        if(vm->pc > insts_len || vm-> pc < 0) {
            vm->status = (error_t) { .type = INDEX_OUT_OF_BOUNDS, .line = vm->pc };
            break;
        }

#ifdef DEBUG
        printf("finished inst: %d\n", vm->pc);
        printf("\n");
#endif
        vm->pc++;
    }

    if(vm->status.type != NO_ERR)
        printf("ERROR: %s at line: %zu\n", error_messages[vm->status.type], vm->status.line+1);
    
    return vm->status.type;
}

#include "../include/handlers.h"
#include "../include/error.h"
#include <stdio.h>

int32_t push_h(vm_t* vm, inst_t* inst) {
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof(int32_t), &inst->arg);
    return 0;
}

int32_t pop_h(vm_t* vm, inst_t* inst) {
    int32_t* result = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(result == NULL) {
        vm->status = (error_t) { .type = STACK_POP_ERR, .line = vm->pc };
        return 0;
    }
    
    return *result;
}

int32_t add_h(vm_t* vm, inst_t* inst) {
    int32_t* y = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL || y == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    int32_t result = *x + *y;
    
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t sub_h(vm_t* vm, inst_t* inst) {
    int32_t* y = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL || y == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    int32_t result = *x - *y;
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t mul_h(vm_t* vm, inst_t* inst) {
    int32_t* y = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL || y == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    int32_t result = *x * *y;
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t div_h(vm_t* vm, inst_t* inst) {
    int32_t* y = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL || y == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    if(*y == 0) {
        vm->status = (error_t) { .type = DIV_ERR, .line = vm->pc };
        return vm->status.type;
    }

    int32_t result = *x / *y;
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t mod_h(vm_t* vm, inst_t* inst) {
    int32_t* y = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL || y == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    if(*y == 0) {
        vm->status = (error_t) { .type = DIV_ERR, .line = vm->pc };
        return vm->status.type;
    }

    int32_t result = *x % *y;
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t neg_h(vm_t* vm, inst_t* inst) {
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    int32_t result = -1 * *x;
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t store_h(vm_t* vm, inst_t* inst) {
    return 0;
}

int32_t load_h(vm_t* vm, inst_t* inst) {
    return 0;
}

int32_t jmp_h(vm_t* vm, inst_t* inst) {
    vm->pc = inst->arg;
    return 0;
}

int32_t jz_h(vm_t* vm, inst_t* inst) {
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    if(*x == 0)
        vm->pc = inst->arg;
    
    return 0;
}

int32_t jnz_h(vm_t* vm, inst_t* inst) {
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    if(*x != 0)
        vm->pc = inst->arg;
    
    return 0;
}

int32_t halt_h(vm_t* vm, inst_t* inst) {
    // if(vm->stack_len != 0) {
    //     vm->status = (error_t) { .line = vm->pc, .type = HALT_WITH_NON_EMPTY_STACK_ERR };
    //     return vm->status.type;
    // }
    return 0;
}

int32_t eq_h(vm_t* vm, inst_t* inst) {
    int32_t* y = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL || y == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    int32_t result = *x == *y;
    
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t neq_h(vm_t* vm, inst_t* inst) {
    int32_t* y = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL || y == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    int32_t result = *x != *y;
    
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t lt_h(vm_t* vm, inst_t* inst) {
    int32_t* y = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL || y == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    int32_t result = *x < *y;
    
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t gt_h(vm_t* vm, inst_t* inst) {
    int32_t* y = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL || y == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    int32_t result = *x > *y;
    
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t le_h(vm_t* vm, inst_t* inst) {
    int32_t* y = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL || y == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    int32_t result = *x <= *y;
    
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t ge_h(vm_t* vm, inst_t* inst) {
    int32_t* y = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));

    if(x == NULL || y == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }

    int32_t result = *x >= *y;
    
    vm->stack = vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

int32_t call_h(vm_t* vm, inst_t* inst) {
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof vm->pc, &vm->pc);
    // vm->pc = *x;
    
    return 0;
}

int32_t ret_h(vm_t* vm, inst_t* inst) {
    int32_t* x = (int32_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(int32_t));
    
    if(x == NULL) {
        vm->status = (error_t) { .type = NOT_ENOUGH_OPERANDS_ERR, .line = vm->pc };
        return 0;
    }
    
    vm->pc = *x;
    
    return 0;
}

int32_t print_h(vm_t* vm, inst_t* inst) {
    if(vm->stack_len == 0) {
        // vm->status = (error_t) { .line = vm->pc, .type = PRINT_EMPTY_STACK_ERR };
        // return vm->status.type;
    }

    if(vm->stack_len != 0) {
        printf("%d\n", vm->stack[vm->stack_len-1]);
    }
    return 0;
}

int32_t read_h(vm_t* vm, inst_t* inst) {
    return 0;
}

int32_t label_h(vm_t* vm, inst_t* inst) {
    return 0;
}

int32_t uhh_h(vm_t* vm, inst_t* inst) {
    return 0;
}

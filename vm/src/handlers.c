#include "../include/handlers.h"

size_t push_h(vm_t* vm, inst_t* inst) {
    return vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof(size_t), &inst->arg);
}

size_t pop_h(vm_t* vm, inst_t* inst) {
    size_t* result = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(result == NULL) {
        // TODO: lancer l'erreur
        // 
        // - créer une variable globale d'erreur
        // - ou la mettre dans la vm
        return 0;
    }
    
    return *result;
}

size_t add_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));
    size_t* y = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL || y == NULL) {
        // TODO: lancer l'erreur
    }

    size_t result = *x + *y;
    
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t sub_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));
    size_t* y = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL || y == NULL) {
        // TODO: lancer l'erreur
    }

    size_t result = *x - *y;
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t mul_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));
    size_t* y = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL || y == NULL) {
        // TODO: lancer l'erreur
    }

    size_t result = *x * *y;
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t div_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));
    size_t* y = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL || y == NULL) {
        // TODO: lancer l'erreur
    }

    if(*y == 0) {
        // TODO: lancer l'erreur
    }

    size_t result = *x / *y;
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t mod_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));
    size_t* y = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL || y == NULL) {
        // TODO: lancer l'erreur
    }

    if(*y == 0) {
        // TODO: lancer l'erreur
    }

    size_t result = *x % *y;
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t neg_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL) {
        // TODO: lancer l'erreur
    }

    size_t result = ~*x;
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t store_h(vm_t* vm, inst_t* inst) {
    return 0;
}

size_t load_h(vm_t* vm, inst_t* inst) {
    return 0;
}

size_t jmp_h(vm_t* vm, inst_t* inst) {
    return 0;
}

size_t jz_h(vm_t* vm, inst_t* inst) {
    return 0;
}

size_t jnz_h(vm_t* vm, inst_t* inst) {
     return 0;
}

size_t halt_h(vm_t* vm, inst_t* inst) {
     return 0;
}

size_t eq_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));
    size_t* y = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL || y == NULL) {
        // TODO: lancer l'erreur
    }

    size_t result = *x == *y;
    
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t neq_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));
    size_t* y = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL || y == NULL) {
        // TODO: lancer l'erreur
    }

    size_t result = *x != *y;
    
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t lt_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));
    size_t* y = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL || y == NULL) {
        // TODO: lancer l'erreur
    }

    size_t result = *x < *y;
    
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t gt_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));
    size_t* y = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL || y == NULL) {
        // TODO: lancer l'erreur
    }

    size_t result = *x > *y;
    
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t le_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));
    size_t* y = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL || y == NULL) {
        // TODO: lancer l'erreur
    }

    size_t result = *x <= *y;
    
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t ge_h(vm_t* vm, inst_t* inst) {
    size_t* x = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));
    size_t* y = (size_t*)vec_pop(vm->stack, &vm->stack_len, sizeof(size_t));

    if(x == NULL || y == NULL) {
        // TODO: lancer l'erreur
    }

    size_t result = *x >= *y;
    
    vec_push(vm->stack, &vm->stack_len, &vm->stack_cap, sizeof result, &result);

    return 0;
}

size_t call_h(vm_t* vm, inst_t* inst) {
     return 0;
}

size_t ret_h(vm_t* vm, inst_t* inst) {
     return 0;
}

size_t print_h(vm_t* vm, inst_t* inst) {
     return 0;
}

size_t read_h(vm_t* vm, inst_t* inst) {
     return 0;
}

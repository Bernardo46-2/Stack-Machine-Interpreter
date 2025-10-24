#ifndef _HANDLERS_H_
#define _HANDLERS_H_

#include <stdlib.h>

#include "vm.h"

size_t push_h(vm_t* vm, inst_t* inst);  // ok
size_t pop_h(vm_t* vm, inst_t* inst);   // ok
size_t add_h(vm_t* vm, inst_t* inst);   // ok
size_t sub_h(vm_t* vm, inst_t* inst);   // ok
size_t mul_h(vm_t* vm, inst_t* inst);   // ok
size_t div_h(vm_t* vm, inst_t* inst);   // ok
size_t mod_h(vm_t* vm, inst_t* inst);   // ok
size_t neg_h(vm_t* vm, inst_t* inst);   // ok
size_t store_h(vm_t* vm, inst_t* inst); // 
size_t load_h(vm_t* vm, inst_t* inst);  // 
size_t jmp_h(vm_t* vm, inst_t* inst);   // 
size_t jz_h(vm_t* vm, inst_t* inst);    // 
size_t jnz_h(vm_t* vm, inst_t* inst);   // 
size_t halt_h(vm_t* vm, inst_t* inst);  // 
size_t eq_h(vm_t* vm, inst_t* inst);    // ok
size_t neq_h(vm_t* vm, inst_t* inst);   // ok
size_t lt_h(vm_t* vm, inst_t* inst);    // ok
size_t gt_h(vm_t* vm, inst_t* inst);    // ok
size_t le_h(vm_t* vm, inst_t* inst);    // ok
size_t ge_h(vm_t* vm, inst_t* inst);    // ok
size_t call_h(vm_t* vm, inst_t* inst);  // 
size_t ret_h(vm_t* vm, inst_t* inst);   // 
size_t print_h(vm_t* vm, inst_t* inst); // 
size_t read_h(vm_t* vm, inst_t* inst);  // 

#endif

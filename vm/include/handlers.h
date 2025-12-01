#ifndef _HANDLERS_H_
#define _HANDLERS_H_

#include <stdlib.h>
#include <stdio.h>

#include "vm.h"

extern FILE* tty;

int32_t push_h(vm_t* vm, inst_t* inst);  // ok
int32_t pop_h(vm_t* vm, inst_t* inst);   // ok
int32_t add_h(vm_t* vm, inst_t* inst);   // ok
int32_t sub_h(vm_t* vm, inst_t* inst);   // ok
int32_t mul_h(vm_t* vm, inst_t* inst);   // ok
int32_t div_h(vm_t* vm, inst_t* inst);   // ok
int32_t mod_h(vm_t* vm, inst_t* inst);   // ok
int32_t neg_h(vm_t* vm, inst_t* inst);   // ok
int32_t store_h(vm_t* vm, inst_t* inst); // ok
int32_t load_h(vm_t* vm, inst_t* inst);  // ok
int32_t jmp_h(vm_t* vm, inst_t* inst);   // ok
int32_t jz_h(vm_t* vm, inst_t* inst);    // ok
int32_t jnz_h(vm_t* vm, inst_t* inst);   // ok
int32_t halt_h(vm_t* vm, inst_t* inst);  // ok
int32_t eq_h(vm_t* vm, inst_t* inst);    // ok
int32_t neq_h(vm_t* vm, inst_t* inst);   // ok
int32_t lt_h(vm_t* vm, inst_t* inst);    // ok
int32_t gt_h(vm_t* vm, inst_t* inst);    // ok
int32_t le_h(vm_t* vm, inst_t* inst);    // ok
int32_t ge_h(vm_t* vm, inst_t* inst);    // ok
int32_t call_h(vm_t* vm, inst_t* inst);  // ok
int32_t ret_h(vm_t* vm, inst_t* inst);   // ok
int32_t print_h(vm_t* vm, inst_t* inst); // ok
int32_t printc_h(vm_t* vm, inst_t* inst); // ok
int32_t read_h(vm_t* vm, inst_t* inst);  // ok
int32_t label_h(vm_t* vm, inst_t* inst); // ok
int32_t uhh_h(vm_t* vm, inst_t* inst);   // ok

#endif

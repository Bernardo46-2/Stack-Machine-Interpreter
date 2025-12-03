#ifndef _ERROR_H_
#define _ERROR_H_

#include "../../utils/include/utils.h"

enum error_type {
    NO_ERR,
    STACK_POP_ERR,
    NOT_ENOUGH_OPERANDS_ERR,
    DIV_ERR,
    PRINT_EMPTY_STACK_ERR,
    HALT_WITH_NON_EMPTY_STACK_ERR,
    UNEXPECTED_INSTRUCTION,
    NON_EXISTANT_ADDRESS,
    TTY_NOT_INITIALIZED,
    INDEX_OUT_OF_BOUNDS,
};

typedef struct {
    enum error_type type;
    size_t line;
} error_t;

extern const char* error_messages[];

#endif

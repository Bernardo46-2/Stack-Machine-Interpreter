#ifndef _ERROR_H_
#define _ERROR_H_

#include "../../utils/include/utils.h"

enum error_type {
    DIV_ERR,
    STACK_POP_ERR,
};

typedef struct {
    enum error_type type;
    size_t line;
} error_t;

#endif

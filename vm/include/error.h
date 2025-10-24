#ifndef _ERROR_H_
#define _ERROR_H_

#include "../../utils/include/utils.h"

typedef struct {
    size_t type;
    size_t line;
} error_t;

#endif

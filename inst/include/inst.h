#ifndef _INST_H_
#define _INST_H_

#include <stdlib.h>

enum inst_type {
    PUSH,
    POP,
    ADD,
    SUB,
    MUL,
    DIV,
    MOD,
    NEG,

    STORE,
    LOAD,

    JMP,
    JZ,
    JNZ,
    HALT,

    EQ,
    NEQ,
    LT,
    GT,
    LE,
    GE,

    CALL,
    RET,
    PRINT,
    READ,
};

typedef struct {
    char* name;
    size_t addr;
} lbl_t;

typedef union {
    enum inst_type type;
    union {
        size_t val;
        lbl_t lbl;
    } arg;
} inst_t;

#endif

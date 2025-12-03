#include "../include/error.h"

const char* error_messages[] = {
    "No error.. shouldn't ever be printed.",
    "tried to pop from an empty stack",
    "not enough operands on the stack",
    "division by 0",
    "tried to print value from an empty stack",
    "program halted with non empty stack",
    "unexpected instruction",
    "address does not exist",
    "tty was not initialized",
    "index out of bounds",
};

#ifndef _PARSER_H_
#define _PARSER_H_

#include "../../inst/include/inst.h"

lbl_t** parse_labels(char** lines, size_t len, size_t* lbls_len);
inst_t** parse_insts(char** strs, size_t strs_len);

#endif

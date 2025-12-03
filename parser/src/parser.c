#include "../include/parser.h"
#include "../../utils/include/utils.h"
#include "../../vm/include/error.h"

#include <error.h>
#include <stdio.h>

lbl_t** parse_labels(char** lines, size_t len, size_t* lbls_len) {
    lbl_t** lbls = (lbl_t**)malloc(DEFAULT_BUFFER_SIZE * sizeof(lbl_t*));
    size_t lbls_cap = DEFAULT_BUFFER_SIZE;

    for(size_t i = 0; i < len; i++) {
        size_t start = 0;
        
        while(is_space(lines[i][start]))
            start++;

        size_t j = start;
        char first[32];
        int count = sscanf(lines[i], "%31s", first);

        if(count > 0 && strcmp(first, "LABEL") == 0) {
            j += 5;
            while(is_space(lines[i][j]))
                j++;

            lbl_t* lbl = (lbl_t*)malloc(sizeof(lbl_t));
            lbl->addr = i;
            lbl->name = lines[i] + j;

            while(!is_space(lines[i][j]))
                j++;
            if(is_space(lines[i][j]))
                lines[i][j] = '\0';
            
            lbls = vec_push(lbls, lbls_len, &lbls_cap, sizeof(lbl_t*), &lbl);
        } else {
            while(lines[i][j] != '\0') {
                if(lines[i][j] == ':') {
                    lines[i][j] = '\0';
                    lbl_t* lbl = (lbl_t*)malloc(sizeof(lbl_t));
                    lbl->addr = i;
                    lbl->name = lines[i] + start;

                    j = start;
                    while(is_letter(lines[i][j]) || is_number(lines[i][j]))
                        j++;
                    lines[i][j] = '\0';
                        
                    lbls = vec_push(lbls, lbls_len, &lbls_cap, sizeof(lbl_t*), &lbl);
                } else {
                    j++;
                }
            }
        }
    }

    return lbls;
}

static enum inst_type get_type(char* str, int* has_arg) {
    enum inst_type type;
    *has_arg = 0;
    
    if(!strcmp(str, "PUSH")) {
        *has_arg = 1;
        type = PUSH;
    } else if(!strcmp(str, "POP")) {
        type = POP;
    } else if(!strcmp(str, "ADD")) {
        type = ADD;
    } else if(!strcmp(str, "SUB")) {
        type = SUB;
    } else if(!strcmp(str, "MUL")) {
        type = MUL;
    } else if(!strcmp(str, "DIV")) {
        type = DIV;
    } else if(!strcmp(str, "MOD")) {
        type = MOD;
    } else if(!strcmp(str, "NEG")) {
        type = NEG;
    } else if(!strcmp(str, "STORE")) {
        *has_arg = 1;
        type = STORE;
    } else if(!strcmp(str, "LOAD")) {
        *has_arg = 1;
        type = LOAD;
    } else if(!strcmp(str, "JMP")) {
        *has_arg = 1;
        type = JMP;
    } else if(!strcmp(str, "JZ")) {
        *has_arg = 1;
        type = JZ;
    } else if(!strcmp(str, "JNZ")) {
        *has_arg = 1;
        type = JNZ;
    } else if(!strcmp(str, "HALT")) {
        type = HALT;
    } else if(!strcmp(str, "EQ")) {
        type = EQ;
    } else if(!strcmp(str, "NEQ")) {
        type = NEQ;
    } else if(!strcmp(str, "LT")) {
        type = LT;
    } else if(!strcmp(str, "GT")) {
        type = GT;
    } else if(!strcmp(str, "LE")) {
        type = LE;
    } else if(!strcmp(str, "GE")) {
        type = GE;
    } else if(!strcmp(str, "CALL")) {
        *has_arg = 1;
        type = CALL;
    } else if(!strcmp(str, "RET")) {
        type = RET;
    } else if(!strcmp(str, "PRINT")) {
        type = PRINT;
    } else if(!strcmp(str, "PRINTC")) {
        type = PRINTC;
    } else if(!strcmp(str, "READ")) {
        type = READ;
    } else if(!strcmp(str, "LABEL")) {
        type = LABEL;
        *has_arg = 1;
    } else {
        type = UHH;
    }

    return type;
}

static inst_t* parse_inst(char* str, lbl_t** lbls, size_t lbls_len) {
    char command[DEFAULT_BUFFER_SIZE];
    
    size_t i = 0;
    size_t j = 0;
    
    while(is_space(str[i])) i++;
    while(str[i] != '\0' && !is_space(str[i])) command[j++] = str[i++];
    command[j] = '\0';
    while(is_space(str[i])) i++;

    // mettre un \0 à la fin de l'instruction
    j = i;
    while(str[j] && !is_space(str[j])) j++;
    str[j] = '\0';

    int has_arg = 0;
    inst_t* inst = (inst_t*)malloc(sizeof(inst_t));
    inst->type = get_type(command, &has_arg);
    
    if(has_arg) {
        if(inst->type == JMP || inst->type == JZ || inst->type == JNZ || inst->type == CALL) {
            if(all(is_number, str + i)) {
                inst->arg.i = atoi(str + i);
                inst->arg.i = inst->arg.i / 4 - 1;
            } else {
                int found = 0;
                for(size_t k = 0; k < lbls_len; k++) {
                    if(strcmp(lbls[k]->name, str + i) == 0) {
                        inst->arg.i = lbls[k]->addr;
                        found = 1;
                    }
                }

                if(!found) {
                    printf("ERROR: did not find label\n");
                }
            }
        } else if(inst->type == UHH) {
            printf("ERROR: %s at line: %zu\n", error_messages[UNEXPECTED_INSTRUCTION], i+1);
        } else if(inst->type == LOAD || inst->type == STORE) {
            inst->arg.s = str + i;
        } else if(all(is_number, str + i)) {
            inst->arg.i = atoi(str + i);
        }
    }

    return inst;
}

inst_t** parse_insts(char** strs, size_t strs_len) {
    inst_t** insts = (inst_t**)malloc(strs_len * sizeof(inst_t*));
    
    size_t lbls_len = 0;
    lbl_t** lbls = parse_labels(strs, strs_len, &lbls_len);

#ifdef DEBUG
    for(size_t i = 0; i < lbls_len; i++) {
        printf("lbl { name: '%s', addr: %zu }\n", lbls[i]->name, lbls[i]->addr);
    }
#endif

    for(size_t i = 0; i < strs_len; i++) {
        insts[i] = parse_inst(strs[i], lbls, lbls_len);
    }

    return insts;
}

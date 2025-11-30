#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils/include/utils.h"
#include "vm/include/vm.h"
#include "parser/include/parser.h"

char** read_lines(size_t* len) {
    size_t cap = 16;
    char** lines = (char**)malloc(cap * sizeof(char*));
    *len = 0;

    int reading = 0;

    do {
        char* buf = (char*)malloc(DEFAULT_BUFFER_SIZE * sizeof(char));
        reading = fgets(buf, DEFAULT_BUFFER_SIZE, stdin) != NULL;
        buf[strcspn(buf, "\n")] = '\0';
        buf[strcspn(buf, "\r")] = '\0';
        
        if(reading)
            lines = vec_push(lines, len, &cap, sizeof(char*), &buf);
        else
            free(buf);
    } while(reading);

    return lines;
}

int main() {
    int exit_code = 0;
    
    char** lines;
    size_t lines_len;
    lines = read_lines(&lines_len);
    
#ifdef DEBUG
    for(size_t i = 0; i < lines_len; i++) {
        printf("%s\n", lines[i]);
    }
    printf("\n");
#endif

    inst_t** insts = parse_insts(lines, lines_len);

    vm_t* vm = vm_new();
    exit_code = vm_run(vm, insts, lines_len);
    vm_delete(vm);
    
    return exit_code;
}

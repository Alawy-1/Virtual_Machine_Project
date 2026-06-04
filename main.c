#include <stdio.h>
#include "vm.h"
 
int main(void)
{
    VM vm;
    vm_init(&vm);
 
    Instruction code[] = {
        /* ip  opcode       src0  src1  dst */
        {  OPCODE_AND,      0,    1,    2  },  /* r2 = r0 AND  r1       */
        {  OPCODE_OR,       0,    1,    2  },  /* r2 = r0 OR   r1       */
        {  OPCODE_NOT,      0,    0,    2  },  /* r2 = NOT r0           */
        {  OPCODE_XOR,      0,    1,    2  },  /* r2 = r0 XOR  r1       */
        {  OPCODE_NAND,     0,    1,    2  },  /* r2 = r0 NAND r1       */
        {  OPCODE_STORE,    0,    0,    2  },  /* mem[2] = r0  (dst=addr)*/
        {  OPCODE_LOAD,     1,    0,    3  },  /* r3 = mem[r1]  r1=6    */
        {  OPCODE_SHL,      0,    0,    3  },  /* r3 = r0 SHL           */
    };
 
    Program program = {
        .offset       = 0,
        .data_size    = 0,
        .code_size    = (int32_t)sizeof(code),
        .instructions = code,
        .count        = (int)(sizeof(code) / sizeof(code[0])),
        .initial_cpu  = { .r = {1, 6, 0, 0}, .ip = 0 },
    };
 
    vm_execute(&vm, &program);
 
    printf("\n");
    vm_dump_memory(&vm, 16);
 
    return 0;
}

#ifndef VM_H
#define VM_H
 
#include <stdint.h>
#include <stdbool.h>
 
#define DEFAULT_MEMORY_SIZE 1024
#define NUM_REGISTERS       4
 
typedef struct {
    uint16_t r[NUM_REGISTERS];  
    uint16_t ip;                
} CPU;
 
typedef struct {
    uint8_t data[DEFAULT_MEMORY_SIZE];
    int     allocated;        
} Memory;

typedef struct {
    uint16_t opcode : 3;    
    uint16_t src0   : 2;    
    uint16_t src1   : 2;   
    uint16_t dst    : 2;   
} Instruction;
 
typedef struct {
    int32_t      offset;        /* load offset into memory   */
    int32_t      data_size;     /* size of data segment      */
    int32_t      code_size;     /* size of code segment      */
    Instruction *instructions;  /* instruction array         */
    int          count;         /* number of instructions    */
    CPU          initial_cpu;   /* register state at start   */
} Program;
 
typedef struct {
    CPU    cpu;
    Memory memory;
} VM;
 

typedef enum {
    OPCODE_AND   = 0,   
    OPCODE_OR    = 1,   
    OPCODE_NOT   = 2,   
    OPCODE_XOR   = 3,   
    OPCODE_NAND  = 4,
    OPCODE_LOAD  = 5,
    OPCODE_STORE = 6,
    OPCODE_SHL   = 7,
    OPCODE_COUNT
} Opcode;
 

void vm_init(VM *vm);
 

bool vm_execute(VM *vm, Program *program);
 

void vm_dump_registers(const VM *vm);
 

void vm_dump_memory(const VM *vm, int n);
 
#endif 
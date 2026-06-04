#include <stdio.h>
#include <string.h>
#include "vm.h"

typedef uint16_t (*opcode_fn)(uint16_t a, uint16_t b, VM *vm, const Instruction *inst);
 

static uint16_t fn_and(uint16_t a, uint16_t b, VM *vm, const Instruction *inst)
{
    (void)vm; (void)inst;
    return a & b;
}
 
static uint16_t fn_or(uint16_t a, uint16_t b, VM *vm, const Instruction *inst)
{
    (void)vm; (void)inst;
    return a | b;
}
 
static uint16_t fn_not(uint16_t a, uint16_t b, VM *vm, const Instruction *inst)
{
    (void)b; (void)vm; (void)inst;
    return ~a;
}
 
static uint16_t fn_xor(uint16_t a, uint16_t b, VM *vm, const Instruction *inst)
{
    (void)vm; (void)inst;
    return a ^ b;
}
 
static uint16_t fn_nand(uint16_t a, uint16_t b, VM *vm, const Instruction *inst)
{
    (void)vm; (void)inst;
    return ~(a & b);
}

static uint16_t fn_load(uint16_t a, uint16_t b, VM *vm, const Instruction *inst)
{
    (void)b; (void)inst;
    uint16_t addr = a;
    if (addr >= DEFAULT_MEMORY_SIZE) {
        fprintf(stderr, "  [LOAD]  address %u out of bounds!\n", addr);
        return 0;
    }
    return (uint16_t)vm->memory.data[addr];
}

static uint16_t fn_store(uint16_t a, uint16_t b, VM *vm, const Instruction *inst)
{
    (void)b;
    uint16_t addr = inst->dst;          /* dst field = memory address */
    if (addr >= DEFAULT_MEMORY_SIZE) {
        fprintf(stderr, "  [STORE] address %u out of bounds!\n", addr);
        return a;
    }
    vm->memory.data[addr] = (uint8_t)(a & 0xFF);
    if (addr >= (uint16_t)vm->memory.allocated)
        vm->memory.allocated = addr + 1;
    return a;                           /* echo value into dst reg   */
}
 
static uint16_t fn_shl(uint16_t a, uint16_t b, VM *vm, const Instruction *inst)
{
    (void)b; (void)vm; (void)inst;
    return (uint16_t)(a << 1);
}
 
typedef struct {
    Opcode    opcode;
    opcode_fn function;
    char      name[6];
} OpcodeEntry;
 
static const OpcodeEntry opcode_table[OPCODE_COUNT] = {
    { OPCODE_AND,   fn_and,   "AND"   },
    { OPCODE_OR,    fn_or,    "OR"    },
    { OPCODE_NOT,   fn_not,   "NOT"   },
    { OPCODE_XOR,   fn_xor,   "XOR"   },
    { OPCODE_NAND,  fn_nand,  "NAND"  },
    { OPCODE_LOAD,  fn_load,  "LOAD"  },
    { OPCODE_STORE, fn_store, "STORE" },
    { OPCODE_SHL,   fn_shl,   "SHL"   },
};
 
void vm_init(VM *vm)
{
    memset(vm, 0, sizeof(VM));
}
 
bool vm_execute(VM *vm, Program *program)
{
    /* Load initial CPU state from the program */
    vm->cpu = program->initial_cpu;
 
    printf("=== VM START ===\n");
    vm_dump_registers(vm);
    printf("\n");
 
    for (vm->cpu.ip = 0; vm->cpu.ip < (uint16_t)program->count; vm->cpu.ip++) {
 
        Instruction *inst = &program->instructions[vm->cpu.ip];
 
        if (inst->opcode >= OPCODE_COUNT) {
            fprintf(stderr, "[ip=%d] unknown opcode %d\n", vm->cpu.ip, inst->opcode);
            return false;
        }
 
        uint16_t a = vm->cpu.r[inst->src0];
        uint16_t b = vm->cpu.r[inst->src1];
 
        uint16_t result = opcode_table[inst->opcode].function(a, b, vm, inst);
 
    
        vm->cpu.r[inst->dst] = result;
 
        if (inst->opcode == OPCODE_STORE) {
            printf("[ip=%d] %-5s  r%d(%d): mem[%d] = %d\n",
                   vm->cpu.ip,
                   opcode_table[inst->opcode].name,
                   inst->src0, a,
                   inst->dst,
                   (uint8_t)(a & 0xFF));
        } else if (inst->opcode == OPCODE_LOAD) {
            printf("[ip=%d] %-5s  mem[r%d=%d]: r%d = %d\n",
                   vm->cpu.ip,
                   opcode_table[inst->opcode].name,
                   inst->src0, a,
                   inst->dst, result);
        } else {
            printf("[ip=%d] %-5s  r%d(%d)  r%d(%d): r%d = %d\n",
                   vm->cpu.ip,
                   opcode_table[inst->opcode].name,
                   inst->src0, a,
                   inst->src1, b,
                   inst->dst,  result);
        }
    }
 
    printf("\n=== VM END ===\n");
    vm_dump_registers(vm);
 
    return true;
}
 
void vm_dump_registers(const VM *vm)
{
    printf("Registers:  r0=%-6d r1=%-6d r2=%-6d r3=%-6d  ip=%d\n",
           vm->cpu.r[0], vm->cpu.r[1],
           vm->cpu.r[2], vm->cpu.r[3],
           vm->cpu.ip);
}
 
void vm_dump_memory(const VM *vm, int n)
{
    if (n > DEFAULT_MEMORY_SIZE) n = DEFAULT_MEMORY_SIZE;
    printf("Memory (first %d bytes):\n  ", n);
    for (int i = 0; i < n; i++) {
        printf("%02X ", vm->memory.data[i]);
        if ((i + 1) % 16 == 0) printf("\n  ");
    }
    printf("\n");
}
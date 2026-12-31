#ifndef ZINC_H
#define ZINC_H

/* all of the emu/asm was written by abhi so its his fault always*/
#include <stddef.h>

#define ZINC_MEM_SIZE 65536
#define ZINC_NUM_REGS 11

enum {
    REG_A = 0, REG_B, REG_C, REG_D,
    REG_IP, REG_SS, REG_SO, REG_MS,
    REG_I, REG_O, REG_ST
};

typedef enum {
    STEP_CONTINUE = 0,
    STEP_HALT = 1,
    // STEP_INPUT = 2,
    // STEP_OUTPUT = 3
    //  unused for now
} ZincStepResult;

typedef struct {
    unsigned short regs[ZINC_NUM_REGS];
    unsigned char ram[ZINC_MEM_SIZE];
    int is_signed;
    unsigned short output_code;
} ZincEmu;



void zinc_emu_init(ZincEmu *emu);
void zinc_emu_reset(ZincEmu *emu);
void zinc_emu_load(ZincEmu *emu, const unsigned char *data, size_t length);
ZincStepResult zinc_emu_step(ZincEmu *emu);

typedef struct {
    unsigned char *bytes;
    size_t length;
} ZincAsmResult;

unsigned short zinc_read_reg(ZincEmu *emu, unsigned long reg, int forceSign);
unsigned short zinc_read_ram(ZincEmu *emu, unsigned long addr, int forceSign);
ZincAsmResult zinc_assemble(const char *source);
void zinc_asm_free(ZincAsmResult *result);
#endif
#include "zinc.h"
#include <string.h>

static unsigned short read_u16(const ZincEmu *emu, unsigned long addr)
{
    if (addr + 1 >= ZINC_MEM_SIZE)
        return 0;
    return (unsigned short)(emu->ram[addr] | (emu->ram[addr + 1] << 8));
}

static void write_u16(ZincEmu *emu, unsigned long addr, unsigned short val)
{
    if (addr + 1 >= ZINC_MEM_SIZE)
        return;
    emu->ram[addr] = val & 0xFF;
    emu->ram[addr + 1] = (val >> 8) & 0xFF;
}

static void write_reg(ZincEmu *emu, unsigned short idx, unsigned short val)
{
    if (idx >= ZINC_NUM_REGS)
        return;
    emu->regs[idx] = val;
    if (idx == REG_ST) {
        emu->is_signed = (val & 1) == 1;
    }
}

static unsigned short R_I(const ZincEmu *emu, unsigned short f, unsigned short param, unsigned short bit)
{
    if ((f >> bit) & 1)
        return param;
    if (param < ZINC_NUM_REGS)
        return emu->regs[param];
    return 0;
}

unsigned short zinc_read_reg(ZincEmu *emu, unsigned long reg, int forceSign)
{
    if (reg >= ZINC_NUM_REGS)
        return 0;
    if (forceSign || emu->is_signed)
        return (unsigned short) (short) emu->regs[reg];
    return emu->regs[reg];
}

unsigned short zinc_read_ram(ZincEmu *emu, unsigned long addr, int forceSign)
{
    unsigned short val = read_u16(emu, addr);
    if (forceSign || emu->is_signed)
        return (unsigned short) (short) val;
    return val;
}

void zinc_emu_init(ZincEmu *emu)
{
    zinc_emu_reset(emu);
}

void zinc_emu_reset(ZincEmu *emu)
{
    memset(emu->regs, 0, sizeof(emu->regs));
    memset(emu->ram, 0, sizeof(emu->ram));
    emu->regs[REG_SS] = 16384;
    emu->regs[REG_MS] = 32768;
    emu->is_signed = 0;
    emu->output_code = 0;
}

void zinc_emu_load(ZincEmu *emu, const unsigned char *data, size_t length)
{
    size_t copy_len = (length < ZINC_MEM_SIZE) ? length : ZINC_MEM_SIZE;
    memcpy(emu->ram, data, copy_len);
}

ZincStepResult zinc_emu_step(ZincEmu *emu)
{
    unsigned short ip;
    unsigned long pc_addr;
    unsigned short instr, f, opcode;
    unsigned short a, b, c;

    ip = emu->regs[REG_IP];
    write_reg(emu, REG_IP, ip + 1);

    pc_addr = (unsigned long)ip * 8;
    if (pc_addr + 6 >= ZINC_MEM_SIZE)
        return STEP_HALT;

    instr = read_u16(emu, pc_addr);
    f = (instr >> 13) & 0x7;
    opcode = instr & 0x1FFF;

    a = read_u16(emu, pc_addr + 2);
    b = read_u16(emu, pc_addr + 4);
    c = read_u16(emu, pc_addr + 6);

    switch (opcode) {
    case 0:     /* mov */
        write_reg(emu, b, R_I(emu, f, a, 0));
        break;
    case 1:
        {       /* add */
            unsigned long va = (f & 1) ? a : emu->regs[a];
            unsigned long vb = (f & 2) ? b : emu->regs[b];
            unsigned long res;
            unsigned long overflow_limit;

            if (emu->is_signed) {
                long sum = (long) (short) va + (long) (short) vb;
                res = (unsigned long) sum;
                overflow_limit = 32768;
            } else {
                res = va + vb;
                overflow_limit = 65535;
            }

            if (res > overflow_limit) {
                write_reg(emu, REG_ST, emu->regs[REG_ST] | 2);
            }
            write_reg(emu, c, res & 0xFFFF);
            break;
        }
    case 2:
        {       /* sub */
            unsigned short va = R_I(emu, f, a, 0);
            unsigned short vb = R_I(emu, f, b, 1);
            write_reg(emu, c, va - vb);
            break;
        }
    case 3:
        {       /* mul */
            unsigned long res = (unsigned long) R_I(emu, f, a, 0) * (unsigned long) R_I(emu, f, b, 1);
            write_reg(emu, REG_C, (res >> 16) & 0xFFFF);
            write_reg(emu, REG_D, res & 0xFFFF);
            break;
        }
    case 4:
        write_reg(emu, c, R_I(emu, f, a, 0) & R_I(emu, f, b, 1));
        break;      /* and */
    case 5:
        write_reg(emu, c, R_I(emu, f, a, 0) | R_I(emu, f, b, 1));
        break;      /* or */
    case 6:
        write_reg(emu, c, R_I(emu, f, a, 0) ^ R_I(emu, f, b, 1));
        break;      /* xor */
    case 7:
        write_reg(emu, c, ~R_I(emu, f, a, 0));
        break;      /* not */

    case 8:
        write_reg(emu, REG_IP, R_I(emu, f, c, 2));
        break;      /* jmp */
    case 9:
        if (R_I(emu, f, a, 0) < R_I(emu, f, b, 1))
            write_reg(emu, REG_IP, R_I(emu, f, c, 2));
        break;
    case 10:
        if (R_I(emu, f, a, 0) <= R_I(emu, f, b, 1))
            write_reg(emu, REG_IP, R_I(emu, f, c, 2));
        break;
    case 11:
        if (R_I(emu, f, a, 0) > R_I(emu, f, b, 1))
            write_reg(emu, REG_IP, R_I(emu, f, c, 2));
        break;
    case 12:
        if (R_I(emu, f, a, 0) >= R_I(emu, f, b, 1))
            write_reg(emu, REG_IP, R_I(emu, f, c, 2));
        break;
    case 13:
        if (R_I(emu, f, a, 0) == R_I(emu, f, b, 1))
            write_reg(emu, REG_IP, R_I(emu, f, c, 2));
        break;
    case 14:
        if (R_I(emu, f, a, 0) != R_I(emu, f, b, 1))
            write_reg(emu, REG_IP, R_I(emu, f, c, 2));
        break;

    case 15:
        {       /* save */
            unsigned short addr = (f & 1) ? a : emu->regs[a];
            unsigned short val = ((f >> 1) & 1) ? b : emu->regs[b];
            write_u16(emu, addr, val);
            break;
        }
    case 16:
        {       /* load */
            unsigned short addr = (f & 1) ? a : emu->regs[a];
            write_reg(emu, b, read_u16(emu, addr));
            break;
        }
    case 17:
        {       /* push */
            unsigned short sp = emu->regs[REG_SS] + emu->regs[REG_SO];
            write_u16(emu, sp, R_I(emu, f, a, 0));
            write_reg(emu, REG_SO, emu->regs[REG_SO] + 2);
            break;
        }
    case 18:
        {       /* pop */
            unsigned short sp;
            write_reg(emu, REG_SO, emu->regs[REG_SO] - 2);
            sp = emu->regs[REG_SS] + emu->regs[REG_SO];
            write_reg(emu, a, read_u16(emu, sp));
            break;
        }
    case 19:
        return STEP_HALT;   /* halt */

    case 20:
        write_reg(emu, c, R_I(emu, f, a, 0) << (R_I(emu, f, b, 1) & 15));
        break;      /* shl */
    case 21:
        write_reg(emu, c, R_I(emu, f, a, 0) >> (R_I(emu, f, b, 1) & 15));
        break;      /* shr */

    case 22:
        {       /* int */
            // no interrupts until we properly decide on them
            // unsigned short int_id = R_I(emu, f, a, 0);
            // if (int_id == 1)
            //     return STEP_INPUT;
            // emu->output_code = int_id;
            // return STEP_OUTPUT;
        }
    case 23:
        {       /* dsave */
            unsigned short addr = (f & 1) ? a : emu->regs[a];
            unsigned short val1 = ((f >> 1) & 1) ? b : emu->regs[b];
            unsigned short val2 = ((f >> 2) & 1) ? c : emu->regs[c];
            write_u16(emu, addr, val1);
            write_u16(emu, addr + 2, val2);
            break;
        }
    }
    return STEP_CONTINUE;
}
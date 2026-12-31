#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include "src/emu_src/zinc.h"

static void dump_registers(ZincEmu *emu) {
    printf("  A:0x%04X B:0x%04X C:0x%04X D:0x%04X\n", 
           emu->regs[REG_A], emu->regs[REG_B], emu->regs[REG_C], emu->regs[REG_D]);
    printf("  IP:0x%04X SS:0x%04X SO:0x%04X MS:0x%04X\n", 
           emu->regs[REG_IP], emu->regs[REG_SS], emu->regs[REG_SO], emu->regs[REG_MS]);
    printf("  I:0x%04X O:0x%04X ST:0x%04X\n", 
           emu->regs[REG_I], emu->regs[REG_O], emu->regs[REG_ST]);
}

#define TEST(name) static void test_##name(void) { \
    ZincEmu emu; \
    ZincAsmResult res; \
    ZincStepResult sr;

#define RUN(src) \
    zinc_emu_init(&emu); \
    res = zinc_assemble(src "\n\thalt"); \
    assert(res.bytes != NULL); \
    zinc_emu_load(&emu, res.bytes, res.length); \
    do { \
        sr = zinc_emu_step(&emu); \
    } while (sr == STEP_CONTINUE); \
    zinc_asm_free(&res);

#define END(name) \
    dump_registers(&emu); \
    printf("PASS: " #name "\n\n"); \
}

TEST(mov)
    RUN("mov 42, A\nmov A, B")
    assert(emu.regs[REG_A] == 42);
    assert(emu.regs[REG_B] == 42);
END(mov)

TEST(math)
    RUN("mov 15, A\nmov 20, B\nadd A, B, C\nsub C, A, D\nmul C, D")
    assert(emu.regs[REG_C] == 0);
    assert(emu.regs[REG_D] == 700);
END(math)

TEST(bitwise)
    RUN("mov 0x0F, A\nmov 0x05, B\nand A, B, C\nor A, B, D\nxor A, B, I\nnot A, O")
    assert(emu.regs[REG_C] == 0x05);
    assert(emu.regs[REG_D] == 0x0F);
    assert(emu.regs[REG_I] == 0x0A);
    assert(emu.regs[REG_O] == 0xFFF0);
END(bitwise)

TEST(stack)
    RUN("mov 1337, A\npush A\npop B")
    assert(emu.regs[REG_A] == 1337);
    assert(emu.regs[REG_B] == 1337);
    assert(emu.regs[REG_SO] == 0);
END(stack)

TEST(memory)
    RUN("mov 1000, A\nmov 55, B\nsave A, B\nload A, C")
    assert(emu.regs[REG_C] == 55);
END(memory)

TEST(jumps)
    RUN("mov 10, A\nmov 10, B\njme A, B, 4\nmov 99, A\nmov 1, C")
    assert(emu.regs[REG_A] == 10);
    assert(emu.regs[REG_C] == 1);
END(jumps)

static void benchmark_cpu(void) {
    ZincEmu emu;
    ZincAsmResult res;
    clock_t start, end;
    double elapsed;
    double hz;
    long i;
    long iterations;

    iterations = 10000000L;
    zinc_emu_init(&emu);
    res = zinc_assemble("mov 1, A\nmov 1, B\nadd A, B, C\njmp 2");
    assert(res.bytes != NULL);
    zinc_emu_load(&emu, res.bytes, res.length);

    start = clock();
    for (i = 0; i < iterations; i++) {
        zinc_emu_step(&emu);
    }
    end = clock();

    elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    if (elapsed > 0.0) {
        hz = (double)iterations / elapsed;
        printf("CPU Speed: %.2f Hz (%.2f MHz)\n", hz, hz / 1000000.0);
    }
    zinc_asm_free(&res);
}

int main(void) {
    test_mov();
    test_math();
    test_bitwise();
    test_stack();
    test_memory();
    test_jumps();
    puts("ALL TESTS PASSED\n---");
    benchmark_cpu();
    return 0;
}

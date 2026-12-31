#include "zinc.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ZINC_OPCODES \
    X(mov,   0,  0, 1, 0, 2) \
    X(add,   1,  0, 1, 2, 3) \
    X(sub,   2,  0, 1, 2, 3) \
    X(mul,   3,  0, 1, 0, 2) \
    X(and,   4,  0, 1, 2, 3) \
    X(or,    5,  0, 1, 2, 3) \
    X(xor,   6,  0, 1, 2, 3) \
    X(not,   7,  0, 2, 0, 2) \
    X(jmp,   8,  2, 0, 0, 1) \
    X(jml,   9,  0, 1, 2, 3) \
    X(jmle,  10, 0, 1, 2, 3) \
    X(jmb,   11, 0, 1, 2, 3) \
    X(jmbe,  12, 0, 1, 2, 3) \
    X(jme,   13, 0, 1, 2, 3) \
    X(jmne,  14, 0, 1, 2, 3) \
    X(save,  15, 0, 1, 0, 2) \
    X(load,  16, 0, 1, 0, 2) \
    X(push,  17, 0, 0, 0, 1) \
    X(pop,   18, 0, 0, 0, 1) \
    X(halt,  19, 0, 0, 0, 0) \
    X(shl,   20, 0, 1, 2, 3) \
    X(shr,   21, 0, 1, 2, 3) \
    X(int,   22, 0, 0, 0, 1) \
    X(dsave, 23, 0, 1, 2, 3)

typedef struct {
    char name[64];
    unsigned long val;
} ZincSymbol;

static ZincSymbol static_data[1024];
static ZincSymbol constants[1024];
static int static_ct = 0;
static int const_ct = 0;

static const char *REGS[] =
    { "A", "B", "C", "D", "IP", "SS", "SO", "MS", "I", "O", "ST" };

static int resolve_reg(const char *t)
{
    int i;
    for (i = 0; i < ZINC_NUM_REGS; i++) {
        if (!strcmp(REGS[i], t)) {
            return i;
        }
    }
    return -1;
}

static unsigned long parse_num(const char *t, int *is_num)
{
    int neg = 0;
    int base = 10;
    unsigned long value;
    char *endptr;

    *is_num = 1;

    if (*t == '+' || *t == '-') {
        neg = (*t == '-');
        t++;
    }

    if (!strncmp(t, "0x", 2) || !strncmp(t, "0X", 2)) {
        base = 16;
        t += 2;
    } else if (!strncmp(t, "0b", 2) || !strncmp(t, "0B", 2)) {
        base = 2;
        t += 2;
    } else if (!strncmp(t, "0o", 2) || !strncmp(t, "0O", 2)) {
        base = 8;
        t += 2;
    }

    if (*t == '+' || *t == '-') {
        if (*t == '-') {
            neg = !neg;
        }
        t++;
    }

    if (!*t) {
        *is_num = 0;
        return 0;
    }

    value = strtoul(t, &endptr, base);

    if (endptr == t) {
        *is_num = 0;
        return 0;
    }

    if (neg) {
        return (unsigned long)(-(long)value);
    }

    return value;
}

static int get_opcode(const char *op)
{
#define X(name, val, m0, m1, m2, len) \
    if (!strcmp(op, #name)) return val;
    ZINC_OPCODES
#undef X

    return -1;
}

static void get_map(const char *op, int *map, int *len)
{
#define X(name, val, m0, m1, m2, length) \
    if (!strcmp(op, #name)) { \
        if (length > 0) map[0] = m0; \
        if (length > 1) map[1] = m1; \
        if (length > 2) map[2] = m2; \
        *len = length; \
        return; \
    }
    ZINC_OPCODES
#undef X

    *len = 0;
}

static void emit16(unsigned short v, unsigned char **b, size_t *sz, size_t *cp)
{
    if (*sz + 2 > *cp) {
        *cp *= 2;
        *b = (unsigned char *)realloc(*b, *cp);
    }
    (*b)[(*sz)++] = v & 0xFF;
    (*b)[(*sz)++] = (v >> 8) & 0xFF;
}

static void emit32(unsigned long v, unsigned char **b, size_t *sz, size_t *cp)
{
    if (*sz + 4 > *cp) {
        *cp *= 2;
        *b = (unsigned char *)realloc(*b, *cp);
    }
    (*b)[(*sz)++] = v & 0xFF;
    (*b)[(*sz)++] = (v >> 8) & 0xFF;
    (*b)[(*sz)++] = (v >> 16) & 0xFF;
    (*b)[(*sz)++] = (v >> 24) & 0xFF;
}

ZincAsmResult zinc_assemble(const char *source)
{
    ZincAsmResult res;
    char *src;
    char lines[2048][128];
    int line_ct = 0;
    char *line;
    unsigned long offset = 0;
    size_t cap = 1024;
    size_t sz = 0;
    unsigned char *buf;
    int i;

    res.bytes = NULL;
    res.length = 0;
    static_ct = 0;
    const_ct = 0;

    src = (char *)malloc(strlen(source) + 1);
    if (!src) {
        return res;
    }
    strcpy(src, source);

    line = strtok(src, "\n\r");
    while (line && line_ct < 2048) {
        char *c = strchr(line, ';');
        if (c)
            *c = '\0';
        if (strlen(line) > 0)
            strcpy(lines[line_ct++], line);
        line = strtok(NULL, "\n\r");
    }

    for (i = 0; i < line_ct; i++) {
        char tmp[128];
        char *cmd;
        strcpy(tmp, lines[i]);
        
        cmd = strtok(tmp, " \t,");
        if (!cmd)
            continue;
            
        if (!strcmp(cmd, "label")) {
            char *n = strtok(NULL, " \t,:");
            if (n) {
                strcpy(static_data[static_ct].name, n);
                static_data[static_ct++].val = offset;
            }
        } else if (!strcmp(cmd, "const")) {
            char *n = strtok(NULL, " \t,:");
            char *v = strtok(NULL, " \t,:");
            int is_num;
            unsigned long nv;
            if (v) {
                nv = parse_num(v, &is_num);
                if (is_num && n) {
                    strcpy(constants[const_ct].name, n);
                    constants[const_ct++].val = nv;
                }
            }
        } else if (!strcmp(cmd, "db")) {
            while (strtok(NULL, " \t,"))
                offset += 1;
        } else if (!strcmp(cmd, "dw")) {
            while (strtok(NULL, " \t,"))
                offset += 2;
        } else if (!strcmp(cmd, "dd")) {
            while (strtok(NULL, " \t,"))
                offset += 4;
        } else if (get_opcode(cmd) != -1) {
            offset += 8;
        }
    }

    buf = (unsigned char *)malloc(cap);

    for (i = 0; i < line_ct; i++) {
        char tmp[128];
        char *cmd;
        
        strcpy(tmp, lines[i]);
        cmd = strtok(tmp, " \t,");
        
        if (!cmd || !strcmp(cmd, "label") || !strcmp(cmd, "const"))
            continue;

        if (!strcmp(cmd, "db") || !strcmp(cmd, "dw") || !strcmp(cmd, "dd")) {
            char *t;
            while ((t = strtok(NULL, " \t,"))) {
                int isn;
                unsigned long v = parse_num(t, &isn);
                if (!isn) {
                    int c;
                    for (c = 0; c < const_ct; c++) {
                        if (!strcmp(constants[c].name, t)) {
                            v = constants[c].val;
                            break;
                        }
                    }
                }
                
                if (!strcmp(cmd, "db")) {
                    if (sz + 1 > cap) {
                        cap *= 2;
                        buf = (unsigned char *)realloc(buf, cap);
                    }
                    buf[sz++] = v & 0xFF;
                } else if (!strcmp(cmd, "dw")) {
                    emit16((unsigned short)v, &buf, &sz, &cap);
                } else {
                    emit32(v, &buf, &sz, &cap);
                }
            }
        } else {
            int op = get_opcode(cmd);
            if (op != -1) {
                int map[3];
                int map_len;
                unsigned short f = 0;
                unsigned short p[3] = { 0, 0, 0 };
                char *t;
                int a_idx = 0;
                
                get_map(cmd, map, &map_len);
                
                while ((t = strtok(NULL, " \t,")) && a_idx < map_len) {
                    int slot = map[a_idx++];
                    int r = resolve_reg(t);
                    if (r != -1) {
                        p[slot] = (unsigned short)r;
                    } else {
                        int isn;
                        unsigned long v = parse_num(t, &isn);
                        if (isn) {
                            f |= (1 << slot);
                            p[slot] = (unsigned short)v;
                        } else {
                            int fd = 0;
                            int c, s;
                            f |= (1 << slot);
                            
                            for (c = 0; c < const_ct; c++) {
                                if (!strcmp(constants[c].name, t)) {
                                    p[slot] = (unsigned short)constants[c].val;
                                    fd = 1;
                                    break;
                                }
                            }
                            
                            if (!fd) {
                                for (s = 0; s < static_ct; s++) {
                                    if (!strcmp(static_data[s].name, t)) {
                                        p[slot] = (unsigned short)static_data[s].val;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
                emit16((unsigned short)((f << 13) | op), &buf, &sz, &cap);
                emit16(p[0], &buf, &sz, &cap);
                emit16(p[1], &buf, &sz, &cap);
                emit16(p[2], &buf, &sz, &cap);
            }
        }
    }
    
    free(src);
    res.bytes = buf;
    res.length = sz;
    return res;
}

void zinc_asm_free(ZincAsmResult *result)
{
    if (result->bytes)
        free(result->bytes);
}
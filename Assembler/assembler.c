#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES   512
#define MAX_LABELS  128
#define MAX_MEM     256

typedef struct {
    char name[64];
    uint8_t addr;
} Label;

typedef struct {
    char mnemonic[32];
    uint8_t opcode;
    int operands; // 0 = implied, 1 = 8-bit imm/addr/label
} InstrSpec;

/* Customize or extend opcodes here to match your exact control ROM */
static const InstrSpec ISA[] = {
    { "HLT",  0x01, 0 },
    { "JMP",  0x02, 1 },
    { "JZ",   0x04, 1 },
    { "JNZ",  0x05, 1 },
    { "JC",   0x06, 1 },
    { "JNC",  0x07, 1 },

    { "LDIA", 0x10, 1 },
    { "LDA",  0x11, 1 },
    { "STA",  0x12, 1 },

    { "LDIB", 0x20, 1 },
    { "LDB",  0x21, 1 },
    { "STB",  0x22, 1 },

    { "LDX",  0x30, 1 },
    { "LDXM", 0x31, 1 }, // LDX [n]
    { "STX",  0x32, 1 }, // STX [n]
    { "STAX", 0x33, 0 }, // RAM[X] <- A
    { "INX",  0x34, 0 }, // X <- X + 1

    { "ADD",  0x40, 0 },
    { "ADDI", 0x44, 1 },
    { "SUBI", 0x45, 1 },
};

static const int ISA_COUNT = sizeof(ISA) / sizeof(ISA[0]);

static Label labels[MAX_LABELS];
static int label_count = 0;

static char *trim(char *s) {
    while (*s && isspace((unsigned char)*s)) s++;
    char *end = s + strlen(s);
    while (end > s && isspace((unsigned char)*(end - 1))) end--;
    *end = '\0';
    return s;
}

static void strip_comment(char *s) {
    for (int i = 0; s[i]; i++) {
        if (s[i] == ';' || (s[i] == '/' && s[i + 1] == '/')) {
            s[i] = '\0';
            break;
        }
    }
}

static int parse_u8(const char *tok, uint8_t *out) {
    if (!tok || !*tok) return 0;
    char *end = NULL;
    long val = 0;
    if (strncmp(tok, "0x", 2) == 0 || strncmp(tok, "0X", 2) == 0) {
        val = strtol(tok + 2, &end, 16);
    } else if (strncmp(tok, "0b", 2) == 0 || strncmp(tok, "0B", 2) == 0) {
        val = strtol(tok + 2, &end, 2);
    } else {
        val = strtol(tok, &end, 10);
    }
    if (*end != '\0' || val < 0 || val > 255) return 0;
    *out = (uint8_t)val;
    return 1;
}

static int find_label(const char *name, uint8_t *addr) {
    for (int i = 0; i < label_count; i++) {
        if (strcmp(labels[i].name, name) == 0) {
            *addr = labels[i].addr;
            return 1;
        }
    }
    return 0;
}

static void add_label(const char *name, uint8_t addr, int line_no) {
    uint8_t dummy;
    if (find_label(name, &dummy)) {
        fprintf(stderr, "Line %d: duplicate label '%s'\n", line_no, name);
        exit(1);
    }
    if (label_count >= MAX_LABELS) {
        fprintf(stderr, "Too many labels\n");
        exit(1);
    }
    snprintf(labels[label_count].name, sizeof(labels[label_count].name), "%s", name);
    labels[label_count].addr = addr;
    label_count++;
}

static const InstrSpec *find_instr(const char *m) {
    char upper[32];
    size_t n = strlen(m);
    if (n >= sizeof(upper)) return NULL;
    for (size_t i = 0; i <= n; i++) upper[i] = (char)toupper((unsigned char)m[i]);
    for (int i = 0; i < ISA_COUNT; i++) {
        if (strcmp(ISA[i].mnemonic, upper) == 0) return &ISA[i];
    }
    return NULL;
}

/* Splits a cleaned line into optional label, mnemonic, and optional operand */
static void parse_line(char *line, char *lbl_out, char *mnem_out, char *op_out) {
    lbl_out[0] = mnem_out[0] = op_out[0] = '\0';
    char *colon = strchr(line, ':');
    char *rest = line;
    if (colon) {
        size_t len = (size_t)(colon - line);
        if (len >= 64) len = 63;
        memcpy(lbl_out, line, len);
        lbl_out[len] = '\0';
        strcpy(lbl_out, trim(lbl_out));
        rest = colon + 1;
    }
    rest = trim(rest);
    if (!*rest) return;

    char *p = rest;
    char *m_dst = mnem_out;
    while (*p && !isspace((unsigned char)*p) && (m_dst - mnem_out) < 31) {
        *m_dst++ = *p++;
    }
    *m_dst = '\0';

    p = trim(p);
    if (*p) {
        snprintf(op_out, 128, "%s", p);
    }
}

static int resolve_operand(const char *op, uint8_t *val, int line_no) {
    if (parse_u8(op, val)) return 1;
    if (find_label(op, val)) return 1;
    fprintf(stderr, "Line %d: unresolved operand or out-of-range value '%s'\n", line_no, op);
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <program.asm> [output.hex]\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("fopen input");
        return 1;
    }

    char lines[MAX_LINES][256];
    int line_count = 0;
    while (line_count < MAX_LINES && fgets(lines[line_count], sizeof(lines[0]), fp)) {
        line_count++;
    }
    fclose(fp);

    uint8_t mem[MAX_MEM];
    memset(mem, 0, sizeof(mem));
    int max_addr_used = -1;

    /* PASS 1: Record label addresses */
    uint8_t pc = 0;
    for (int i = 0; i < line_count; i++) {
        char buf[256];
        snprintf(buf, sizeof(buf), "%s", lines[i]);
        strip_comment(buf);
        char *s = trim(buf);
        if (!*s) continue;

        char lbl[64], mnem[32], op[128];
        parse_line(s, lbl, mnem, op);
        if (lbl[0]) add_label(lbl, pc, i + 1);
        if (!mnem[0]) continue;

        if (strcmp(mnem, ".org") == 0 || strcmp(mnem, ".ORG") == 0) {
            uint8_t org_addr;
            if (!parse_u8(op, &org_addr)) {
                fprintf(stderr, "Line %d: invalid .org '%s'\n", i + 1, op);
                return 1;
            }
            pc = org_addr;
        } else if (strcmp(mnem, ".db") == 0 || strcmp(mnem, ".DB") == 0) {
            /* Count comma-separated bytes */
            int count = 1;
            for (char *c = op; *c; c++) if (*c == ',') count++;
            pc = (uint8_t)(pc + count);
        } else {
            const InstrSpec *spec = find_instr(mnem);
            if (!spec) {
                fprintf(stderr, "Line %d: unknown instruction '%s'\n", i + 1, mnem);
                return 1;
            }
            pc = (uint8_t)(pc + 1 + spec->operands);
        }
    }

    /* PASS 2: Emit machine code bytes */
    pc = 0;
    for (int i = 0; i < line_count; i++) {
        char buf[256];
        snprintf(buf, sizeof(buf), "%s", lines[i]);
        strip_comment(buf);
        char *s = trim(buf);
        if (!*s) continue;

        char lbl[64], mnem[32], op[128];
        (void)lbl;
        parse_line(s, lbl, mnem, op);
        if (!mnem[0]) continue;

        if (strcmp(mnem, ".org") == 0 || strcmp(mnem, ".ORG") == 0) {
            uint8_t org_addr;
            parse_u8(op, &org_addr);
            pc = org_addr;
        } else if (strcmp(mnem, ".db") == 0 || strcmp(mnem, ".DB") == 0) {
            char *tok = strtok(op, ",");
            while (tok) {
                uint8_t b;
                if (!resolve_operand(trim(tok), &b, i + 1)) return 1;
                mem[pc] = b;
                if ((int)pc > max_addr_used) max_addr_used = (int)pc;
                pc++;
                tok = strtok(NULL, ",");
            }
        } else {
            const InstrSpec *spec = find_instr(mnem);
            mem[pc] = spec->opcode;
            if ((int)pc > max_addr_used) max_addr_used = (int)pc;
            pc++;
            if (spec->operands == 1) {
                if (!*op) {
                    fprintf(stderr, "Line %d: '%s' requires an operand\n", i + 1, mnem);
                    return 1;
                }
                uint8_t val;
                if (!resolve_operand(op, &val, i + 1)) return 1;
                mem[pc] = val;
                if ((int)pc > max_addr_used) max_addr_used = (int)pc;
                pc++;
            }
        }
    }

    FILE *out = stdout;
    if (argc >= 3) {
        out = fopen(argv[2], "w");
        if (!out) {
            perror("fopen output");
            return 1;
        }
    }

    fprintf(out, "v2.0 raw\n");
    int end_addr = (max_addr_used < 0) ? 0 : max_addr_used;
    for (int addr = 0; addr <= end_addr; addr++) {
        fprintf(out, "%02x%c", mem[addr], ((addr + 1) % 16 == 0 || addr == end_addr) ? '\n' : ' ');
    }

    if (out != stdout) fclose(out);
    return 0;
}
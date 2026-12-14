#include "fsa.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int name_op(const char *s) {
    for (int i = 0; i < 64; i++) if (strcmp(s, fsa_op_name(i)) == 0) return i;
    return -1;
}

int fsa_disassemble(const uint8_t *mem, uint32_t nwords, char *out, int outlen) {
    if (outlen < 1) return -1;
    int used = 0;
    out[0] = 0;
    for (uint32_t i = 0; i < nwords; i++) {
        uint16_t w = (uint16_t)(mem[i * 2] | (mem[i * 2 + 1] << 8));
        int imm = fsa_imm4(w);
        char line[64];
        if (imm < 8)
            snprintf(line, sizeof line, "%s r%d, r%d, r%d\n", fsa_op_name(fsa_op(w)), fsa_rd(w), fsa_rs(w), imm);
        else
            snprintf(line, sizeof line, "%s r%d, r%d, #%d\n", fsa_op_name(fsa_op(w)), fsa_rd(w), fsa_rs(w), imm);
        int n = (int)strlen(line);
        if (used + n + 1 > outlen) return -1;
        memcpy(out + used, line, (size_t)n + 1);
        used += n;
    }
    return used;
}

typedef struct {
    char name[32];
    int addr; /* byte address */
} Label;

typedef struct {
    uint16_t word;
    int fix; /* 0 none, 1 relative to branch op, 2 absolute */
    int lab;
    int site; /* byte address of the branch opcode */
} Word;

static const char *skip(const char *s) {
    while (*s && isspace((unsigned char)*s)) s++;
    return s;
}

static int tok(const char **ps, char *buf, int n) {
    const char *s = skip(*ps);
    if (!*s || *s == ';' || *s == '\n') { *ps = s; buf[0] = 0; return 0; }
    int i = 0;
    if (*s == '#') {
        buf[i++] = '#';
        s++;
        while (*s && (isdigit((unsigned char)*s) || *s == '-' || *s == '+') && i < n - 1) buf[i++] = *s++;
        buf[i] = 0;
        *ps = s;
        return 1;
    }
    while (*s && !isspace((unsigned char)*s) && *s != ',' && *s != ';' && *s != ':' && i < n - 1) buf[i++] = *s++;
    buf[i] = 0;
    if (*s == ':') { /* caller sees colon by empty? keep it */
        /* attach nothing; the scanner for labels is separate */
    }
    *ps = s;
    return i > 0;
}

static int find_lab(Label *L, int n, const char *name) {
    for (int i = 0; i < n; i++) if (strcmp(L[i].name, name) == 0) return i;
    return -1;
}

static int add_lab(Label *L, int *n, int cap, const char *name, int addr, char *err, int errlen) {
    int id = find_lab(L, *n, name);
    if (id >= 0) {
        if (L[id].addr >= 0 && addr >= 0) {
            snprintf(err, (size_t)errlen, "duplicate label %s", name);
            return -1;
        }
        if (addr >= 0) L[id].addr = addr;
        return 0;
    }
    if (*n >= cap) { snprintf(err, (size_t)errlen, "too many labels"); return -1; }
    snprintf(L[*n].name, sizeof L[*n].name, "%s", name);
    L[*n].addr = addr;
    (*n)++;
    return 0;
}

static int parse_reg(const char *s, int *out) {
    if (s[0] != 'r' || !isdigit((unsigned char)s[1])) return -1;
    int v = atoi(s + 1);
    if (v < 0 || v > 7) return -1;
    *out = v;
    return 0;
}

static int parse_imm4(const char *s, int *imm4) {
    if (s[0] == 'r') {
        int r;
        if (parse_reg(s, &r)) return -1;
        *imm4 = r;
        return 0;
    }
    if (s[0] == '#') {
        int v = atoi(s + 1);
        if (v < 0 || v > 15) return -1;
        *imm4 = v;
        return 0;
    }
    return -1;
}

static int emit(Word *w, int *n, int cap, uint16_t word) {
    if (*n >= cap) return -1;
    w[*n].word = word;
    w[*n].fix = 0;
    w[*n].lab = -1;
    w[*n].site = 0;
    (*n)++;
    return 0;
}

static int fits_i4(long v) { return v >= -8 && v <= 7; }
static int enc_i4(long v) { return (int)(v & 15); }

int fsa_assemble(const char *src, uint8_t *mem, uint32_t mem_size, uint32_t *nwords,
                 char *err, int errlen) {
    if (err && errlen) err[0] = 0;
    Label labs[256];
    int nl = 0;
    Word words[4096];
    int nw = 0;
    const char *p = src;
    int line = 1;
    while (*p) {
        const char *line_start = p;
        const char *nlpos = strchr(p, '\n');
        char buf[256];
        int len = nlpos ? (int)(nlpos - p) : (int)strlen(p);
        if (len > 255) len = 255;
        memcpy(buf, p, (size_t)len);
        buf[len] = 0;
        char *cmt = strstr(buf, "//");
        if (cmt) *cmt = 0;
        cmt = strchr(buf, ';');
        if (cmt) *cmt = 0;
        const char *s = skip(buf);
        if (*s) {
            /* label? */
            const char *colon = strchr(s, ':');
            if (colon && (colon == s || !isspace((unsigned char)colon[-1]))) {
                char name[32];
                int i = 0;
                const char *q = s;
                while (q < colon && i < 31 && (isalnum((unsigned char)*q) || *q == '_')) name[i++] = *q++;
                name[i] = 0;
                if (q == colon && i > 0) {
                    if (add_lab(labs, &nl, 256, name, nw * 2, err, errlen)) return -1;
                    s = skip(colon + 1);
                }
            }
        }
        s = skip(s);
        if (*s) {
            char t0[32], t1[32], t2[32], t3[32];
            const char *ss = s;
            tok(&ss, t0, 32);
            ss = skip(ss);
            if (*ss == ',') ss++;
            tok(&ss, t1, 32);
            ss = skip(ss);
            if (*ss == ',') ss++;
            tok(&ss, t2, 32);
            ss = skip(ss);
            if (*ss == ',') ss++;
            tok(&ss, t3, 32);
            int op = name_op(t0);
            int pseudo = 0;
            if (op < 0 && strcmp(t0, ".word") == 0) {
                long v = strtol(t1[0] ? t1 : "0", 0, 0);
                if (emit(words, &nw, 4096, (uint16_t)v)) { snprintf(err, (size_t)errlen, "line %d: too long", line); return -1; }
                pseudo = 1;
            }
            if (!pseudo && op < 0) {
                snprintf(err, (size_t)errlen, "line %d: unknown mnemonic %s", line, t0);
                return -1;
            }
            if (!pseudo && t1[0] == 0) {
                /* bare mnemonic */
                if (emit(words, &nw, 4096, fsa_enc(op, 0, 0, 0))) return -1;
            } else if (!pseudo && t2[0] == 0 && t1[0]) {
                /* one operand: IMM n, BRA/BZ/BN/JMP/CALL label, or . handled */
                if (op == FSA_OP_IMM) {
                    long v = strtol(t1, 0, 0);
                    if (emit(words, &nw, 4096, fsa_enc(FSA_OP_IMM, 0, 0, 0))) return -1;
                    if (emit(words, &nw, 4096, (uint16_t)v)) return -1;
                } else if (op == FSA_OP_BRA || op == FSA_OP_BZ || op == FSA_OP_BN || op == FSA_OP_JMP || op == FSA_OP_CALL) {
                    int id = find_lab(labs, nl, t1);
                    if (id < 0) {
                        if (add_lab(labs, &nl, 256, t1, -1, err, errlen)) return -1;
                        id = nl - 1;
                    }
                    if (emit(words, &nw, 4096, fsa_enc(FSA_OP_IMM, 0, 0, 0))) return -1;
                    int pay = nw;
                    if (emit(words, &nw, 4096, 0)) return -1;
                    int site = nw * 2;
                    if (emit(words, &nw, 4096, fsa_enc(op, 0, 0, 0))) return -1;
                    words[pay].fix = (op == FSA_OP_JMP || op == FSA_OP_CALL) ? 2 : 1;
                    words[pay].lab = id;
                    words[pay].site = site;
                } else {
                    snprintf(err, (size_t)errlen, "line %d: bad operands", line);
                    return -1;
                }
            } else if (!pseudo && t3[0] == 0 && t1[0] && t2[0]) {
                /* two operands: LI rd, imm   MOV rd, rs */
                int rd;
                if (parse_reg(t1, &rd)) { snprintf(err, (size_t)errlen, "line %d: bad reg", line); return -1; }
                if (op == FSA_OP_LI || op == FSA_OP_SHL || op == FSA_OP_SHR) {
                    long v = strtol(t2, 0, 0);
                    if (fits_i4(v)) {
                        if (emit(words, &nw, 4096, fsa_enc(op, rd, 0, enc_i4(v)))) return -1;
                    } else {
                        if (emit(words, &nw, 4096, fsa_enc(FSA_OP_IMM, 0, 0, 0))) return -1;
                        if (emit(words, &nw, 4096, (uint16_t)v)) return -1;
                        if (emit(words, &nw, 4096, fsa_enc(op, rd, 0, 0))) return -1;
                    }
                } else if (op == FSA_OP_MOV) {
                    int rs;
                    if (parse_reg(t2, &rs)) { snprintf(err, (size_t)errlen, "line %d: bad reg", line); return -1; }
                    if (emit(words, &nw, 4096, fsa_enc(op, rd, rs, 0))) return -1;
                } else {
                    snprintf(err, (size_t)errlen, "line %d: expected 3 operands", line);
                    return -1;
                }
            } else if (!pseudo && t1[0] && t2[0] && t3[0]) {
                int rd, rs, imm4;
                if (parse_reg(t1, &rd) || parse_reg(t2, &rs) || parse_imm4(t3, &imm4)) {
                    snprintf(err, (size_t)errlen, "line %d: bad canonical operands", line);
                    return -1;
                }
                if (emit(words, &nw, 4096, fsa_enc(op, rd, rs, imm4))) return -1;
            }
        }
        if (!nlpos) break;
        p = nlpos + 1;
        line++;
        (void)line_start;
    }
    if ((uint32_t)nw * 2 > mem_size) {
        snprintf(err, (size_t)errlen, "program does not fit (%d words)", nw);
        return -1;
    }
    for (int i = 0; i < nw; i++) {
        if (!words[i].fix) continue;
        if (words[i].lab < 0 || labs[words[i].lab].addr < 0) {
            snprintf(err, (size_t)errlen, "undefined label");
            return -1;
        }
        int target = labs[words[i].lab].addr;
        if (words[i].fix == 2) words[i].word = (uint16_t)target;
        else {
            int next = words[i].site + 2;
            int off = target - next;
            if (off < -32768 || off > 32767) {
                snprintf(err, (size_t)errlen, "branch out of range");
                return -1;
            }
            words[i].word = (uint16_t)(int16_t)off;
        }
    }
    memset(mem, 0, mem_size);
    for (int i = 0; i < nw; i++) {
        mem[i * 2] = (uint8_t)words[i].word;
        mem[i * 2 + 1] = (uint8_t)(words[i].word >> 8);
    }
    if (nwords) *nwords = (uint32_t)nw;
    return 0;
}

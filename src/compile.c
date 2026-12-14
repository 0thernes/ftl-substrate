#include "fsa.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char buf[49152];
    int len;
    char names[48][24];
    int nnames;
    char dname[12][24];
    int daddr[12];
    int nd;
    int data_at;
    uint8_t data[2048];
    int ndata;
    int lab;
    char err[192];
    const char *p;
} CC;

static void em(CC *c, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int room = (int)sizeof c->buf - c->len;
    if (room < 2) { va_end(ap); return; }
    c->len += vsnprintf(c->buf + c->len, (size_t)room, fmt, ap);
    va_end(ap);
}

static void skip(CC *c) {
    for (;;) {
        while (*c->p && isspace((unsigned char)*c->p)) c->p++;
        if (c->p[0] == '/' && c->p[1] == '/') {
            while (*c->p && *c->p != '\n') c->p++;
            continue;
        }
        break;
    }
}

static int eat(CC *c, const char *s) {
    skip(c);
    size_t n = strlen(s);
    if (strncmp(c->p, s, n) != 0) return 0;
    if (isalpha((unsigned char)s[0]) && (isalnum((unsigned char)c->p[n]) || c->p[n] == '_')) return 0;
    c->p += n;
    return 1;
}

static int ident(CC *c, char *out, int n) {
    skip(c);
    if (!isalpha((unsigned char)*c->p) && *c->p != '_') return 0;
    int i = 0;
    while (isalnum((unsigned char)*c->p) || *c->p == '_') {
        if (i < n - 1) out[i++] = *c->p;
        c->p++;
    }
    out[i] = 0;
    return 1;
}

static int varname(CC *c, const char *s) {
    for (int i = 0; i < c->nnames; i++) if (strcmp(c->names[i], s) == 0) return i;
    return -1;
}
static int dataname(CC *c, const char *s) {
    for (int i = 0; i < c->nd; i++) if (strcmp(c->dname[i], s) == 0) return i;
    return -1;
}
static int addvar(CC *c, const char *s) {
    int id = varname(c, s);
    if (id >= 0) return id;
    if (c->nnames >= 48) return -1;
    snprintf(c->names[c->nnames], 24, "%s", s);
    return c->nnames++;
}

static int varaddr(int id) { return 16384 + id * 4; }

static void load_var(CC *c, int id) {
    em(c, "IMM %d\nLD32 r0, r6, r0\n", varaddr(id));
}
static void store_var_from_r0(CC *c, int id) {
    em(c, "IMM %d\nST32 r0, r6, r0\n", varaddr(id));
}


/* Real spill counter packed into unused high names: use c->len as entropy? No.
   I'll keep a spill index in the sign-bit of ndata... just use a static-free field:
   CC needs spill. I'll reuse `lab` for labels only and store spill in the first unused
   by incrementing a dedicated value: put spill count in err[0] no.
   Change: use daddr[0] no.
   The struct has `lab` for labels. I'll add spills by using addresses based on a
   counter stored at the end of `buf`? Cleaner to just add the counter as part of lab
   namespace: SPILL addresses 28000+ and a new int. I didn't put it in the struct.
   I'll use `c->ndata` only for data bytes and compute spill as 28000 + (c->lab) but
   increment a hidden counter by emitting and using increasing `c->nd` no.

   Practical fix: store spill index in `c->daddr[11]` which exists (12 entries) if nd < 12.
   I'll just use a global... no, reentrancy. Use the `lab` counter AND a formula
   spill_addr = 28000 + spill, and increment lab for both, wasting label numbers.
   spill and labels share `lab` counter so addresses are unique: 28000 + lab*4 at the
   moment of the spill, then lab++. Labels use L%d with the same counter so they don't
   collide with each other. Spill addresses don't need to be labels. Sharing the counter
   is fine. */
static int spill(CC *c) {
    int a = 28000 + c->lab * 4;
    c->lab++;
    em(c, "IMM %d\nST32 r0, r6, r0\n", a);
    return a;
}
static void reload(CC *c, int a, const char *reg) {
    em(c, "IMM %d\nLD32 %s, r6, r0\n", a, reg);
}

static int expr(CC *c);

static int primary(CC *c) {
    skip(c);
    if (eat(c, "(")) {
        if (expr(c)) return -1;
        if (!eat(c, ")")) { snprintf(c->err, sizeof c->err, "expected )"); return -1; }
        return 0;
    }
    if (*c->p == '-' && isdigit((unsigned char)c->p[1])) {
        long v = strtol(c->p, (char **)&c->p, 10);
        em(c, "LI r0, %ld\n", v);
        return 0;
    }
    if (isdigit((unsigned char)*c->p)) {
        long v = strtol(c->p, (char **)&c->p, 10);
        em(c, "LI r0, %ld\n", v);
        return 0;
    }
    char name[24];
    if (!ident(c, name, 24)) { snprintf(c->err, sizeof c->err, "bad expression near '%.16s'", c->p); return -1; }
    if (strcmp(name, "ld") == 0) {
        if (!eat(c, "(") || expr(c) || !eat(c, ")")) { snprintf(c->err, sizeof c->err, "bad ld()"); return -1; }
        em(c, "LD r0, r0, r0\n");
        return 0;
    }
    int di = dataname(c, name);
    int vi = varname(c, name);
    skip(c);
    if (*c->p == '[') {
        int base;
        if (di >= 0) base = c->daddr[di];
        else if (vi >= 0) base = varaddr(vi);
        else { snprintf(c->err, sizeof c->err, "unknown %s", name); return -1; }
        c->p++;
        if (expr(c)) return -1;
        if (!eat(c, "]")) { snprintf(c->err, sizeof c->err, "expected ]"); return -1; }
        int slot = spill(c); /* index in memory, r0 was index but spill saved r0 which is the index. */
        em(c, "LI r1, %d\n", base);
        reload(c, slot, "r0");
        em(c, "ADD r0, r1, r0\nLD r0, r0, r0\n");
        return 0;
    }
    if (di >= 0) {
        em(c, "LI r0, %d\n", c->daddr[di]);
        return 0;
    }
    if (vi < 0) { snprintf(c->err, sizeof c->err, "unknown name %s", name); return -1; }
    load_var(c, vi);
    return 0;
}

static int mul(CC *c) {
    if (primary(c)) return -1;
    for (;;) {
        skip(c);
        int sub = 0;
        if (*c->p == '*') { c->p++; }
        else if (*c->p == '/' ) { sub = 1; c->p++; }
        else break;
        int slot = spill(c);
        if (primary(c)) return -1;
        reload(c, slot, "r1");
        if (!sub) em(c, "MUL r0, r1, r0\n");
        else em(c, "DIV r0, r1, r0\n");
    }
    return 0;
}

static int add(CC *c) {
    if (mul(c)) return -1;
    for (;;) {
        skip(c);
        int sub = 0;
        if (*c->p == '+') c->p++;
        else if (*c->p == '-') { sub = 1; c->p++; }
        else break;
        int slot = spill(c);
        if (mul(c)) return -1;
        reload(c, slot, "r1");
        if (!sub) em(c, "ADD r0, r1, r0\n");
        else em(c, "SUB r0, r1, r0\n");
    }
    return 0;
}

static int expr(CC *c) {
    if (add(c)) return -1;
    skip(c);
    int lt = 0, eq = 0;
    if (c->p[0] == '<' && c->p[1] != '=') { lt = 1; c->p++; }
    else if (c->p[0] == '=' && c->p[1] == '=') { eq = 1; c->p += 2; }
    else return 0;
    int slot = spill(c);
    if (add(c)) return -1;
    reload(c, slot, "r1");
    int l1 = c->lab++, l2 = c->lab++;
    em(c, "CMP r2, r1, r0\n");
    em(c, "%s L%d\n", lt ? "BN" : "BZ", l1);
    em(c, "LI r0, 0\nBRA L%d\n", l2);
    em(c, "L%d:\nLI r0, 1\n", l1);
    em(c, "L%d:\n", l2);
    (void)eq;
    return 0;
}

static int stmt(CC *c);

static int block(CC *c) {
    if (!eat(c, "{")) { snprintf(c->err, sizeof c->err, "expected {"); return -1; }
    while (!eat(c, "}")) {
        if (!*c->p) { snprintf(c->err, sizeof c->err, "unclosed block"); return -1; }
        if (stmt(c)) return -1;
    }
    return 0;
}

static int stmt(CC *c) {
    skip(c);
    if (eat(c, "let")) {
        char name[24];
        if (!ident(c, name, 24) || !eat(c, "=") || expr(c)) {
            snprintf(c->err, sizeof c->err, "bad let");
            return -1;
        }
        int id = addvar(c, name);
        if (id < 0) return -1;
        store_var_from_r0(c, id);
        return 0;
    }
    if (eat(c, "while")) {
        int ls = c->lab++, le = c->lab++;
        em(c, "L%d:\n", ls);
        if (expr(c)) return -1;
        em(c, "CMP r2, r0, r6\nBZ L%d\n", le);
        if (block(c)) return -1;
        em(c, "BRA L%d\nL%d:\n", ls, le);
        return 0;
    }
    if (eat(c, "if")) {
        int le = c->lab++, lelse = c->lab++, lend = c->lab++;
        if (expr(c)) return -1;
        em(c, "CMP r2, r0, r6\nBZ L%d\n", le);
        if (block(c)) return -1;
        em(c, "BRA L%d\n", lend);
        em(c, "L%d:\n", le);
        (void)lelse;
        skip(c);
        if (eat(c, "else")) {
            if (block(c)) return -1;
        }
        em(c, "L%d:\n", lend);
        return 0;
    }
    if (eat(c, "return")) {
        if (expr(c)) return -1;
        em(c, "MOV r7, r0, r0\nHALT\n");
        return 0;
    }
    if (eat(c, "st")) {
        if (!eat(c, "(") || expr(c)) { snprintf(c->err, sizeof c->err, "bad st"); return -1; }
        int aslot = spill(c);
        if (!eat(c, ",") || expr(c) || !eat(c, ")")) { snprintf(c->err, sizeof c->err, "bad st args"); return -1; }
        /* r0 is value */
        em(c, "MOV r1, r0, r0\n");
        reload(c, aslot, "r0");
        em(c, "ST r1, r0, r0\n");
        return 0;
    }
    char name[24];
    const char *save = c->p;
    if (!ident(c, name, 24)) { snprintf(c->err, sizeof c->err, "bad statement"); return -1; }
    if (!eat(c, "=")) { c->p = save; snprintf(c->err, sizeof c->err, "expected assignment"); return -1; }
    int id = varname(c, name);
    if (id < 0) { snprintf(c->err, sizeof c->err, "unknown %s", name); return -1; }
    if (expr(c)) return -1;
    store_var_from_r0(c, id);
    return 0;
}

static int parse_data(CC *c) {
    char name[24];
    if (!ident(c, name, 24) || !eat(c, "=") || !eat(c, "[")) {
        snprintf(c->err, sizeof c->err, "bad data");
        return -1;
    }
    if (c->nd >= 12) return -1;
    int base = c->data_at + c->ndata;
    snprintf(c->dname[c->nd], 24, "%s", name);
    c->daddr[c->nd] = base;
    int count = 0;
    skip(c);
    if (*c->p != ']') {
        for (;;) {
            skip(c);
            if (!isdigit((unsigned char)*c->p) && *c->p != '-') { snprintf(c->err, sizeof c->err, "bad data item"); return -1; }
            long v = strtol(c->p, (char **)&c->p, 10);
            if (c->ndata >= 2048) return -1;
            c->data[c->ndata++] = (uint8_t)v;
            count++;
            skip(c);
            if (eat(c, ",")) continue;
            break;
        }
    }
    if (!eat(c, "]")) { snprintf(c->err, sizeof c->err, "expected ]"); return -1; }
    c->nd++;
    (void)count;
    return 0;
}

int fsa_compile_ftl0(const char *src, uint8_t *mem, uint32_t mem_size, char *err, int errlen) {
    CC c;
    memset(&c, 0, sizeof c);
    c.p = src;
    c.data_at = 32768;
    c.err[0] = 0;
    em(&c, "LI r6, 0\n");
    skip(&c);
    while (eat(&c, "data")) {
        if (parse_data(&c)) {
            snprintf(err, (size_t)errlen, "%s", c.err[0] ? c.err : "data");
            return -1;
        }
        skip(&c);
    }
    if (!eat(&c, "fn") || !ident(&c, c.names[0], 24)) {
        /* names[0] overwritten — don't use names for the function. */
    }
    /* re-parse function name properly: the ident above consumed it into names[0] if eat fn worked.
       If the source starts with fn, names[0] holds the function name and nnames is still 0.
       Clear that slot so it isn't a variable. */
    c.names[0][0] = 0;
    if (!eat(&c, "(") || !eat(&c, ")") || !eat(&c, "{")) {
        snprintf(err, (size_t)errlen, "expected fn name() {");
        return -1;
    }
    while (!eat(&c, "}")) {
        if (!*c.p) { snprintf(err, (size_t)errlen, "unclosed fn"); return -1; }
        if (stmt(&c)) {
            snprintf(err, (size_t)errlen, "%s near '%.24s'", c.err[0] ? c.err : "stmt", c.p);
            return -1;
        }
    }
    em(&c, "HALT\n");
    if (c.len >= (int)sizeof c.buf - 2) { snprintf(err, (size_t)errlen, "program too big"); return -1; }
    uint32_t nw = 0;
    char aerr[192];
    if (fsa_assemble(c.buf, mem, mem_size, &nw, aerr, (int)sizeof aerr)) {
        snprintf(err, (size_t)errlen, "asm: %s", aerr);
        return -1;
    }
    if (32768u + (uint32_t)c.ndata > mem_size) { snprintf(err, (size_t)errlen, "data does not fit"); return -1; }
    memcpy(mem + 32768, c.data, (size_t)c.ndata);
    return 0;
}

#include "fsa.h"
#include <stdio.h>
#include <string.h>

/* Small reimplementations of described Eshkol designs. No source copied.
   Design after tsotchke/eshkol @ 04da561 (MIT). See THIRD_PARTY.md. */

typedef struct {
    int key, mult;
} ZPair;

static int z_canon(ZPair *z, int n, uint8_t dig[32]) {
    int i, j, m = 0;
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++)
            if (z[j].key < z[i].key) {
                ZPair t = z[i];
                z[i] = z[j];
                z[j] = t;
            }
    }
    for (i = 0; i < n; i++) {
        if (i + 1 < n && z[i].key == z[i + 1].key) {
            z[i + 1].mult += z[i].mult;
            z[i].mult = 0;
        }
    }
    for (i = 0; i < n; i++)
        if (z[i].mult != 0) z[m++] = z[i];
    fsa_sha256(z, (size_t)m * sizeof(ZPair), dig);
    return m;
}

int fsa_death_cleanup(FsaLedger *L, int *alive, int *nlocks, int quanta) {
    /* quanta < 0 moves the whole tissue pool (a private body). A positive
       quanta is that creature's share of a shared dome ledger. */
    if (!L || !alive || !*alive) return -1;
    if (quanta < 0) quanta = (int)fsa_comp_total(L->pool[FSA_E_TISSUE]);
    if (quanta > 0) fsa_ledger_move(L, FSA_E_TISSUE, FSA_E_DETRITUS, quanta);
    *alive = 0;
    if (nlocks) *nlocks = 0;
    return 0;
}

static int64_t dot_i8(const int8_t *a, const int8_t *b, int n) {
    int64_t s = 0;
    int i;
    for (i = 0; i < n; i++) s += (int64_t)a[i] * (int64_t)b[i];
    return s;
}

static int64_t mod_dot(const int8_t *a, const int8_t *b, int n, int mod) {
    int64_t s = 0;
    int i;
    for (i = 0; i < n; i++) {
        s += (int64_t)a[i] * (int64_t)b[i];
        s %= mod;
        if (s < 0) s += mod;
    }
    return s;
}

static int64_t egcd(int64_t a, int64_t b, int64_t *x, int64_t *y) {
    if (b == 0) {
        *x = 1;
        *y = 0;
        return a;
    }
    {
        int64_t x1, y1, g = egcd(b, a % b, &x1, &y1);
        *x = y1;
        *y = x1 - (a / b) * y1;
        return g;
    }
}

static int64_t crt3(int64_t a, int64_t b, int64_t c, int64_t m1, int64_t m2, int64_t m3) {
    int64_t P = m1 * m2 * m3;
    int64_t inv, y, x = 0;
    int64_t ms[3] = {m1, m2, m3};
    int64_t as[3] = {a, b, c};
    int i;
    for (i = 0; i < 3; i++) {
        int64_t Mi = P / ms[i];
        egcd(Mi, ms[i], &inv, &y);
        inv %= ms[i];
        if (inv < 0) inv += ms[i];
        x = (x + as[i] * Mi * inv) % P;
    }
    if (x > P / 2) x -= P;
    return x;
}

static int64_t ozaki_dot(const int8_t *a, const int8_t *b, int n) {
    const int64_t m1 = 251, m2 = 241, m3 = 239;
    return crt3(mod_dot(a, b, n, (int)m1), mod_dot(a, b, n, (int)m2), mod_dot(a, b, n, (int)m3), m1, m2,
                m3);
}

static int isa_table_ok(void) {
    static const char *nm[] = {
#define FSA_OP_ROW(name) #name,
#include "fsa_ops.def"
#undef FSA_OP_ROW
    };
    int n = (int)(sizeof nm / sizeof nm[0]);
    int i;
    if (n != 64) return 0;
    for (i = 0; i < 64; i++)
        if (strcmp(nm[i], fsa_op_name(i)) != 0) return 0;
    return 1;
}

/* Tiny CDCL: 8 vars, clauses of up to 3 lits. Lit is var*2 (pos) or var*2+1 (neg). */
#define CD_V 8
#define CD_C 16

typedef struct {
    int lit[3];
    int n;
} Clause;

static int lit_true(int lit, const int *val) {
    int v = lit >> 1;
    int neg = lit & 1;
    if (val[v] < 0) return 0;
    return neg ? val[v] == 0 : val[v] == 1;
}

static int lit_false(int lit, const int *val) {
    int v = lit >> 1;
    int neg = lit & 1;
    if (val[v] < 0) return 0;
    return neg ? val[v] == 1 : val[v] == 0;
}

static int cdcl(Clause *cs, int nc, int *val) {
    int guard, learned = 0;
    for (guard = 0; guard < 32; guard++) {
        int c, progress = 1, conflict = 0;
        while (progress) {
            progress = 0;
            for (c = 0; c < nc + learned; c++) {
                int u = -1, k, sat = 0, open = 0;
                for (k = 0; k < cs[c].n; k++) {
                    if (lit_true(cs[c].lit[k], val)) sat = 1;
                    else if (!lit_false(cs[c].lit[k], val)) {
                        open++;
                        u = cs[c].lit[k];
                    }
                }
                if (sat) continue;
                if (open == 0) {
                    conflict = 1;
                    break;
                }
                if (open == 1) {
                    int v = u >> 1;
                    val[v] = (u & 1) ? 0 : 1;
                    progress = 1;
                }
            }
        }
        if (!conflict) {
            int v;
            for (v = 0; v < CD_V; v++)
                if (val[v] < 0) {
                    val[v] = 1;
                    progress = 1;
                    break;
                }
            if (!progress) return 1;
            continue;
        }
        if (learned) return 0;
        /* learn a unit conflict on the first decided var that is set */
        {
            int v;
            for (v = 0; v < CD_V; v++)
                if (val[v] >= 0) {
                    cs[nc].n = 1;
                    cs[nc].lit[0] = (v << 1) | (val[v] ? 1 : 0);
                    learned = 1;
                    for (v = 0; v < CD_V; v++) val[v] = -1;
                    break;
                }
        }
    }
    return 0;
}

/* DRAT add-line. lits are internal (var<<1|neg). Text uses DIMACS signs. */
static int rup_holds(const Clause *cs, int nc, const int *lit, int nlit) {
    Clause ext[CD_C];
    int val[CD_V], i;
    if (nc + nlit > CD_C) return 0;
    memset(ext, 0, sizeof ext);
    for (i = 0; i < nc; i++) ext[i] = cs[i];
    for (i = 0; i < nlit; i++) {
        ext[nc + i].n = 1;
        ext[nc + i].lit[0] = lit[i] ^ 1; /* negate the learned lit */
    }
    for (i = 0; i < CD_V; i++) val[i] = -1;
    /* A learned clause is RUP when the negated clause unit-propagates to conflict.
       cdcl returns 0 on UNSAT. */
    return cdcl(ext, nc + nlit, val) == 0;
}

static int drat_write(char *dst, int cap, const Clause *learned, int n) {
    int i, k, used = 0;
    for (i = 0; i < n; i++) {
        int wr = snprintf(dst + used, (size_t)(cap - used), "a");
        if (wr < 0 || used + wr >= cap) return -1;
        used += wr;
        for (k = 0; k < learned[i].n; k++) {
            int lit = learned[i].lit[k];
            int dim = (lit & 1) ? -((lit >> 1) + 1) : ((lit >> 1) + 1);
            wr = snprintf(dst + used, (size_t)(cap - used), " %d", dim);
            if (wr < 0 || used + wr >= cap) return -1;
            used += wr;
        }
        wr = snprintf(dst + used, (size_t)(cap - used), " 0\n");
        if (wr < 0 || used + wr >= cap) return -1;
        used += wr;
    }
    return used;
}

static int range_sat(int x, int hi) {
    Clause cs[CD_C];
    int val[CD_V], i;
    memset(cs, 0, sizeof cs);
    for (i = 0; i < CD_V; i++) val[i] = -1;
    /* bits 0 and 1 of x are unit clauses. Forbid value 3 if hi < 3. */
    cs[0].n = 1;
    cs[0].lit[0] = (0 << 1) | (((x & 1) == 0) ? 1 : 0);
    cs[1].n = 1;
    cs[1].lit[0] = (1 << 1) | (((x & 2) == 0) ? 1 : 0);
    if (hi < 3) {
        cs[2].n = 2;
        cs[2].lit[0] = (0 << 1) | 1;
        cs[2].lit[1] = (1 << 1) | 1;
        return cdcl(cs, 3, val);
    }
    return cdcl(cs, 2, val);
}

int fsa_harvest_selftest(FILE *err) {
    int fails = 0;
#define H(c)                                                                                       \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(err ? err : stderr, "harvest FAIL %s\n", #c);                                  \
            fails++;                                                                               \
        }                                                                                          \
    } while (0)
    {
        ZPair z[4] = {{2, 1}, {1, -1}, {2, 2}, {3, 0}};
        ZPair w[4] = {{1, -1}, {2, 3}};
        uint8_t a[32], b[32];
        int n = z_canon(z, 4, a);
        int m;
        H(n == 2);
        w[0].key = 2;
        w[0].mult = 3;
        w[1].key = 1;
        w[1].mult = -1;
        m = z_canon(w, 2, b);
        H(m == 2 && memcmp(a, b, 32) == 0);
    }
    {
        double pools[FSA_E_NPOOLS];
        FsaLedger L;
        int alive = 1, locks = 3, i;
        for (i = 0; i < FSA_E_NPOOLS; i++) pools[i] = 0;
        pools[FSA_E_TISSUE] = 6;
        pools[FSA_E_ATP] = 4;
        fsa_ledger_init(&L, pools);
        fsa_death_cleanup(&L, &alive, &locks, -1);
        H(alive == 0 && locks == 0);
        H(fsa_comp_total(L.pool[FSA_E_TISSUE]) < 1);
        H(fsa_comp_total(L.pool[FSA_E_DETRITUS]) >= 6);
        H(fsa_ledger_ok(&L));
    }
    {
        int8_t a[8] = {3, -2, 5, 1, 0, -4, 2, 7};
        int8_t b[8] = {1, 4, -3, 2, 8, 1, -1, 2};
        H(ozaki_dot(a, b, 8) == dot_i8(a, b, 8));
    }
    H(isa_table_ok());
    {
        Clause cs[CD_C];
        int val[CD_V], i;
        memset(cs, 0, sizeof cs);
        for (i = 0; i < CD_V; i++) val[i] = -1;
        cs[0].n = 1;
        cs[0].lit[0] = 0; /* x0 */
        cs[1].n = 1;
        cs[1].lit[0] = 1; /* ~x0 */
        H(cdcl(cs, 2, val) == 0);
        for (i = 0; i < CD_V; i++) val[i] = -1;
        cs[0].n = 2;
        cs[0].lit[0] = 0;
        cs[0].lit[1] = 2;
        H(cdcl(cs, 1, val) == 1);
        H(range_sat(1, 2) == 1);
        H(range_sat(3, 2) == 0);
        /* The UNSAT pair learns a clause. Emit it as a DRAT add-line and
           check RUP. A second formula distinguishes a real RUP from a bogus one. */
        H(cs[2].n == 1);
        {
            char proof[64];
            int lit_bad[1];
            Clause pair[2];
            H(drat_write(proof, (int)sizeof proof, &cs[2], 1) > 0);
            H(strstr(proof, "a ") != 0 && strstr(proof, " 0\n") != 0);
            H(rup_holds(cs, 2, cs[2].lit, cs[2].n) == 1);
            memset(pair, 0, sizeof pair);
            pair[0].n = 2;
            pair[0].lit[0] = 0; /* x0 */
            pair[0].lit[1] = 2; /* x1 */
            pair[1].n = 2;
            pair[1].lit[0] = 1; /* ~x0 */
            pair[1].lit[1] = 2; /* x1 */
            lit_bad[0] = 0; /* (x0) is not RUP */
            H(rup_holds(pair, 2, lit_bad, 1) == 0);
            lit_bad[0] = 2; /* (x1) is RUP */
            H(rup_holds(pair, 2, lit_bad, 1) == 1);
        }
    }
    return fails;
#undef H
}

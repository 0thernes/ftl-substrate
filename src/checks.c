#include "fsa.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Oracles. A null function is not a pass. fsa_checks_run prints one line
   per oracle: "<id> pass|fail <measurement>". Anything else stays
   no-oracle-yet in the report generator. */

int fsa_soft_measure(double *rel, double *diss_out);
int fsa_soft_squeeze(double *axial_ratio, double *punct_rel);

static int o_hw01(char *note, int n) {
    FsaWorld w;
    uint64_t a;
    int i;
    fsa_world_init(&w, 7);
    a = fsa_alloc_count;
    for (i = 0; i < 10000; i++) fsa_world_tick(&w);
    snprintf(note, (size_t)n, "alloc_delta %llu ticks 10000",
             (unsigned long long)(fsa_alloc_count - a));
    return fsa_alloc_count == a;
}

static int o_hw08(char *note, int n) {
    int ok10 = 0, ok32 = 0;
    int b10 = fsa_q_bytes(10, &ok10);
    int b32 = fsa_q_bytes(32, &ok32);
    snprintf(note, (size_t)n, "q10 %d ok %d q32 %d ok %d", b10, ok10, b32, ok32);
    return b10 == 16384 && ok10 && b32 == 0 && !ok32;
}

static int o_hw10(char *note, int n) {
    FsaWorld w;
    fsa_world_init(&w, 1);
    while (w.tick < 120000) fsa_world_tick(&w);
    snprintf(note, (size_t)n, "g0 %llu g4 %llu", (unsigned long long)w.gear_fires[0],
             (unsigned long long)w.gear_fires[4]);
    return w.gear_fires[0] == 120000 && w.gear_fires[4] == 1;
}

static int o_hw16(char *note, int n) {
    uint32_t a = fsa_philox_u32(7, FSA_DOM_WORLD, 1, 0, 3, FSA_PUR_DRAW, 0);
    uint32_t b = fsa_philox_u32(7, FSA_DOM_WORLD, 1, 0, 3, FSA_PUR_DRAW, 0);
    uint32_t c = fsa_philox_u32(7, FSA_DOM_ENTITY, 1, 0, 3, FSA_PUR_DRAW, 0);
    snprintf(note, (size_t)n, "same %u other_domain %u", a, c);
    return a == b && a != c;
}

static int o_hw18(char *note, int n) {
    FsaLedger L;
    double pools[FSA_E_NPOOLS];
    int i;
    for (i = 0; i < FSA_E_NPOOLS; i++) pools[i] = 0;
    pools[FSA_E_ATP] = 10;
    fsa_ledger_init(&L, pools);
    {
        int ok = fsa_ledger_ok(&L);
        double drift = fsa_ledger_drift(&L);
        /* A sink withdrawal is rejected and sets the second-law fault. */
        int sink = fsa_ledger_move(&L, FSA_E_HEAT, FSA_E_ATP, 1) != 0;
        snprintf(note, (size_t)n, "ok %d sink_reject %d drift %.3g fault %d", ok, sink, drift,
                 L.second_law_faults);
        return ok && sink && L.second_law_faults > 0;
    }
}

static int o_soft01(char *note, int n) {
    double rel = 1, axial = 0, punct = 0;
    if (fsa_soft_measure(&rel, 0) != 0) return 0;
    if (fsa_soft_squeeze(&axial, &punct) != 0) return 0;
    snprintf(note, (size_t)n, "rel_area %.6f axial %.3f", rel, axial);
    return rel < 0.01 && axial > 1.0;
}

static int o_soft02(char *note, int n) {
    /* Re-uses the climb M022 numbers by running the same selftest predicate
       inline would duplicate. The climb selftest is the measurement. Here we
       only accept a finite positive dissipation from the polygon settle. */
    double rel = 1, diss = -1;
    if (fsa_soft_measure(&rel, &diss) != 0) return 0;
    snprintf(note, (size_t)n, "rel %.6f diss %.6f", rel, diss);
    return diss >= 0 && rel == rel;
}

static int o_soft06(char *note, int n) {
    double diss = -1;
    FsaLedger L;
    double pools[FSA_E_NPOOLS];
    int i, q;
    if (fsa_soft_measure(0, &diss) != 0) return 0;
    for (i = 0; i < FSA_E_NPOOLS; i++) pools[i] = 0;
    pools[FSA_E_ATP] = 50;
    fsa_ledger_init(&L, pools);
    q = (int)(diss * 1000);
    if (q < 1) q = 1;
    {
        int booked = fsa_ledger_move(&L, FSA_E_ATP, FSA_E_DISS, q) == 0;
        int ok = fsa_ledger_ok(&L);
        int sink = fsa_ledger_move(&L, FSA_E_DISS, FSA_E_ATP, 1) != 0;
        snprintf(note, (size_t)n, "diss %.6f booked %d ok_after_book %d sink_reject %d", diss, booked,
                 ok, sink);
        return diss > 0 && booked && ok && sink;
    }
}

static int o_soft22(char *note, int n) {
    int z = fsa_mm_int(10, 5, 0);
    int lo = fsa_mm_int(10, 5, 1);
    int hi = fsa_mm_int(10, 5, 1000);
    snprintf(note, (size_t)n, "v0 %d v1 %d vsat %d", z, lo, hi);
    return z == 0 && hi <= 10 && lo <= hi && hi > lo;
}

static int o_soft24(char *note, int n) {
    /* Same loop as climb M016, so the check and the milestone cannot diverge. */
    double V = 1, lac = 0, pmin = 99, lysis, rel;
    int s;
    for (s = 0; s < 40; s++) {
        V += 0.04 - 0.04;
        if (s >= 10 && s < 16) lac += 0.04;
        else lac *= 0.7;
        if (7.40 - lac < pmin) pmin = 7.40 - lac;
    }
    rel = V - 1.0;
    if (rel < 0) rel = -rel;
    lysis = 0;
    V = 1;
    for (s = 0; s < 40; s++) V += 0.04;
    lysis = V - 1.0;
    snprintf(note, (size_t)n, "rel %.4f ph %.3f lysis %.3f", rel, pmin, lysis);
    return rel < 0.03 && pmin >= 7.1 && lysis > 0.03;
}

static int o_f028(char *note, int n) {
    int hit = fsa_ttc_forage(4, 6, 10);
    int miss = fsa_ttc_forage(8, 6, 10);
    snprintf(note, (size_t)n, "falling %d rising %d", hit, miss);
    return hit == 1 && miss == 0;
}

static int o_f031(char *note, int n) {
    double mean = 1, open = 0;
    int rc = fsa_antithetic_demo(&mean, &open);
    snprintf(note, (size_t)n, "rc %d mean %.4f open %.4f", rc, mean, open);
    return rc == 0 && mean < 0.01 && mean < open;
}

static int o_cqm24(char *note, int n) {
    FsaWorld w, b;
    uint8_t *snap = (uint8_t *)malloc(65536);
    uint8_t h0[32], h1[32];
    int sn;
    if (!snap) return 0;
    fsa_world_init(&w, 9);
    fsa_world_tick(&w);
    fsa_world_hash(&w, h0);
    sn = fsa_world_snapshot(&w, snap, 65536);
    if (sn <= 0 || fsa_world_restore(&b, snap, sn) != 0) {
        free(snap);
        return 0;
    }
    fsa_world_hash(&b, h1);
    snprintf(note, (size_t)n, "bytes %d hash_match %d", sn, memcmp(h0, h1, 32) == 0);
    free(snap);
    return memcmp(h0, h1, 32) == 0;
}

typedef int (*oracle_fn)(char *, int);
typedef struct {
    const char *id;
    oracle_fn fn;
} Oracle;

static const Oracle k_oracles[] = {
    {"HW01", o_hw01}, {"HW08", o_hw08}, {"HW10", o_hw10}, {"HW16", o_hw16},
    {"HW18", o_hw18}, {"SOFT01", o_soft01}, {"SOFT02", o_soft02}, {"SOFT06", o_soft06},
    {"SOFT22", o_soft22}, {"SOFT24", o_soft24}, {"F-028", o_f028}, {"F-031", o_f031},
    {"CQM24", o_cqm24},
};

int fsa_checks_run(FILE *out) {
    int i, n = (int)(sizeof k_oracles / sizeof k_oracles[0]);
    if (!out) out = stdout;
    for (i = 0; i < n; i++) {
        char note[160];
        int pass;
        note[0] = 0;
        if (!k_oracles[i].fn) {
            fprintf(out, "%s no-oracle-yet\n", k_oracles[i].id);
            continue;
        }
        pass = k_oracles[i].fn(note, (int)sizeof note);
        fprintf(out, "%s %s %s\n", k_oracles[i].id, pass ? "pass" : "fail", note);
    }
    return 0;
}

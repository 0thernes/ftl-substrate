#include "fsa.h"
#include <stdio.h>
#include <string.h>

/* Seed classes, a one-shot governor, a release identity digest, and an
   ablation that must move a score while a sham does not. */

#define DEV_LO 1u
#define DEV_HI 999u
#define OFF_LO 10000u
#define OFF_HI 10999u

static int seed_class(uint32_t s) {
    if (s >= DEV_LO && s <= DEV_HI) return 0;
    if (s >= OFF_LO && s <= OFF_HI) return 1;
    return -1;
}

static int govern(uint32_t *used, int *n, int cap, uint32_t s) {
    int i;
    if (seed_class(s) < 0) return -1;
    for (i = 0; i < *n; i++)
        if (used[i] == s) return -1;
    if (*n >= cap) return -1;
    used[(*n)++] = s;
    return 0;
}

static void identity_digest(uint8_t out[32]) {
    const char *id = "ftl-substrate humunculus schema 1";
    fsa_sha256(id, strlen(id), out);
}

static double ablation(int mode) {
    /* 0 intact, 1 lesion (module removed), 2 sham (touched, still present) */
    double core = 4;
    double extra = 3;
    if (mode == 1) extra = 0;
    return core + extra;
}

int fsa_lineage_selftest(FILE *err) {
    int fails = 0;
    uint32_t used[8];
    int n = 0;
    uint8_t a[32], b[32];
#define L(c)                                                                                       \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(err ? err : stderr, "lineage FAIL %s\n", #c);                                  \
            fails++;                                                                               \
        }                                                                                          \
    } while (0)
    L(seed_class(7) == 0);
    L(seed_class(10001) == 1);
    L(seed_class(5000) == -1);
    L(govern(used, &n, 8, 7) == 0);
    L(govern(used, &n, 8, 7) == -1);
    L(govern(used, &n, 8, 10001) == 0);
    L(govern(used, &n, 8, 5000) == -1);
    identity_digest(a);
    identity_digest(b);
    L(memcmp(a, b, 32) == 0);
    L(ablation(0) == 7 && ablation(1) == 4 && ablation(2) == 7);
    L(ablation(1) < ablation(0) && ablation(2) == ablation(0));
    return fails;
#undef L
}

int fsa_demo_gaps(FILE *out) {
    int bad = 0;
    bad |= fsa_soft_selftest(out);
    bad |= fsa_assay_selftest(out);
    bad |= fsa_hume2_selftest(out);
    bad |= fsa_harvest_selftest(out);
    bad |= fsa_atlasgap_selftest(out);
    bad |= fsa_lineage_selftest(out);
    fprintf(out, "gaps %s\n", bad ? "FAIL" : "ok");
    return bad ? 1 : 0;
}

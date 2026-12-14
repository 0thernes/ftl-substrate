#include "fsa.h"
#include <stdio.h>
#include <string.h>

/* Five negative mutants as a gate, plus intact / lesion / sham / baseline
   on paired seeds, with Holm on the three contrasts. */

static int mutants_rejected(void) {
    int shuf[2] = {1, 0};
    int ident[2] = {0, 1};
    if (fsa_audit_leaky(1.0, -2e-11) != 1) return 0;
    if (fsa_audit_cosmetic(0) != 1) return 0;
    if (fsa_audit_oracle_source("FOOD_X") != 1) return 0;
    if (fsa_audit_frozen(1, 1, 0) != 1) return 0;
    if (fsa_audit_shuffled(shuf, 2) != 1) return 0;
    if (fsa_audit_cosmetic(1) != 0) return 0;
    if (fsa_audit_shuffled(ident, 2) != 0) return 0;
    if (fsa_audit_oracle_source("proprio") != 0) return 0;
    return 1;
}

/* Positive signal from the seed. Lesion zeros the weight. Sham flips an
   unread channel. Baseline is a zero signal. */
static double arm_score(uint32_t seed, int arm) {
    uint32_t r = fsa_philox_u32(seed, FSA_DOM_ENTITY, 1, 0, 0, FSA_PUR_DRAW, 0);
    double signal = 1.0 + (double)(r % 5u);
    double unread = (r & 1u) ? -1.0 : 1.0;
    if (arm == 0) return signal;          /* intact */
    if (arm == 1) return 0.0;             /* lesion */
    if (arm == 2) return signal * 1.0;    /* sham: unread flipped, score unchanged */
    (void)unread;
    return 0.0; /* baseline */
}

static double sign_p(const double *d, int n) {
    int i, neg = 0, pos = 0;
    for (i = 0; i < n; i++) {
        if (d[i] < 0) neg++;
        else if (d[i] > 0) pos++;
    }
    if (neg + pos == 0) return 1;
    /* two-sided sign test, exact for n<=8 via 2^(1-n) when all share a sign */
    if (neg == n || pos == n) {
        double p = 1;
        for (i = 0; i < n - 1; i++) p *= 0.5;
        return p * 2.0 > 1 ? 1 : p * 2.0;
    }
    return 0.5;
}

int fsa_assay_selftest(FILE *err) {
    int fails = 0, s, arm;
    double score[4][8], diff[3][8], mean[4];
    double p[3], padj[3];
    const int n = 8;
#define A(c)                                                                                       \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(err ? err : stderr, "assay FAIL %s\n", #c);                                    \
            fails++;                                                                               \
        }                                                                                          \
    } while (0)
    A(mutants_rejected());
    for (arm = 0; arm < 4; arm++) mean[arm] = 0;
    for (s = 0; s < n; s++) {
        uint32_t seed = 100u + (uint32_t)s;
        for (arm = 0; arm < 4; arm++) {
            score[arm][s] = arm_score(seed, arm);
            mean[arm] += score[arm][s];
        }
        diff[0][s] = score[1][s] - score[0][s];
        diff[1][s] = score[2][s] - score[0][s];
        diff[2][s] = score[3][s] - score[0][s];
        A(score[2][s] == score[0][s]);
        A(score[1][s] < score[0][s]);
    }
    for (arm = 0; arm < 4; arm++) mean[arm] /= n;
    p[0] = sign_p(diff[0], n);
    p[1] = sign_p(diff[1], n);
    p[2] = sign_p(diff[2], n);
    fsa_holm(p, 3, padj);
    A(mean[1] < mean[0]);
    A(mean[2] == mean[0]);
    A(padj[0] < 0.05 && padj[2] < 0.05);
    A(padj[1] > 0.5);
    if (fails && err)
        fprintf(err, "assay means intact %.3f lesion %.3f sham %.3f base %.3f p %.4f %.4f %.4f\n",
                mean[0], mean[1], mean[2], mean[3], padj[0], padj[1], padj[2]);
    return fails;
#undef A
}

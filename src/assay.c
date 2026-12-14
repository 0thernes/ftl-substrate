#include "fsa.h"
#include <math.h>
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

/* Exact Wilcoxon signed-rank, two-sided. Ties get average ranks.
   Zero differences are dropped. Rank sums are stored in half-units so
   x.5 ties stay integers. */
double fsa_wilcoxon_p(const double *d, int n) {
    double mag[32];
    int sgn[32], ord[32], m = 0, i, j;
    int rk[32];
    double ways[700];
    int maxs, W, s;
    double total = 0, tail = 0, p;
    if (n > 32) n = 32;
    for (i = 0; i < n; i++) {
        if (d[i] == 0) continue;
        mag[m] = d[i] < 0 ? -d[i] : d[i];
        sgn[m] = d[i] > 0 ? 1 : -1;
        m++;
    }
    if (m == 0) return 1;
    for (i = 0; i < m; i++) ord[i] = i;
    for (i = 0; i < m; i++)
        for (j = i + 1; j < m; j++)
            if (mag[ord[j]] < mag[ord[i]]) {
                int t = ord[i];
                ord[i] = ord[j];
                ord[j] = t;
            }
    i = 0;
    while (i < m) {
        int k = i;
        double acc = 0;
        while (k < m && mag[ord[k]] == mag[ord[i]]) {
            acc += (double)(k + 1);
            k++;
        }
        acc /= (double)(k - i);
        for (j = i; j < k; j++) rk[ord[j]] = (int)(acc * 2.0 + 0.5);
        i = k;
    }
    memset(ways, 0, sizeof ways);
    ways[0] = 1;
    maxs = 0;
    for (i = 0; i < m; i++) {
        int r = rk[i];
        if (maxs + r >= (int)(sizeof ways / sizeof ways[0])) return 1;
        for (s = maxs; s >= 0; s--) ways[s + r] += ways[s];
        maxs += r;
    }
    W = 0;
    for (i = 0; i < m; i++)
        if (sgn[i] > 0) W += rk[i];
    for (s = 0; s <= maxs; s++) total += ways[s];
    if (total <= 0) return 1;
    for (s = 0; s <= W && s <= maxs; s++) tail += ways[s];
    {
        double ge = 0;
        for (s = W; s <= maxs; s++) ge += ways[s];
        if (ge < tail) tail = ge;
    }
    p = 2.0 * tail / total;
    return p > 1 ? 1 : p;
}

/* Causal weights are the first four. The sham edit has the same Frobenius
   norm and lands entirely on the unused four, so the score does not move. */
static double arm_score_matched(uint32_t seed, int arm) {
    double w[8], edit = 0, dir[4], dn = 0, signal;
    int i;
    uint32_t r = fsa_philox_u32(seed, FSA_DOM_ENTITY, 2, 0, 0, FSA_PUR_DRAW, 0);
    signal = 1.0 + (double)(r % 5u);
    for (i = 0; i < 8; i++) {
        uint32_t u = fsa_philox_u32(seed, FSA_DOM_ENTITY, 2, (uint32_t)i, 0, FSA_PUR_DRAW, 1);
        w[i] = (double)(1 + (u % 5u));
    }
    for (i = 0; i < 4; i++) edit += w[i] * w[i];
    edit = sqrt(edit);
    for (i = 0; i < 4; i++) {
        uint32_t u = fsa_philox_u32(seed, FSA_DOM_ENTITY, 3, (uint32_t)i, 0, FSA_PUR_DRAW, 2);
        dir[i] = (u & 1u) ? 1.0 : -1.0;
        dn += dir[i] * dir[i];
    }
    dn = sqrt(dn);
    if (arm == 1)
        for (i = 0; i < 4; i++) w[i] = 0;
    if (arm == 2 && dn > 0)
        for (i = 0; i < 4; i++) w[4 + i] += dir[i] * (edit / dn);
    if (arm == 3) return 0;
    {
        double score = 0;
        for (i = 0; i < 4; i++) score += w[i] * signal;
        return score;
    }
}

int fsa_assay_selftest(FILE *err) {
    int fails = 0, s, arm;
    double score[4][24], diff[3][24], mean[4];
    double p[3], padj[3];
    const int n = 24;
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
            score[arm][s] = arm_score_matched(seed, arm);
            mean[arm] += score[arm][s];
        }
        diff[0][s] = score[1][s] - score[0][s];
        diff[1][s] = score[2][s] - score[0][s];
        diff[2][s] = score[3][s] - score[0][s];
        A(score[2][s] == score[0][s]);
        A(score[1][s] < score[0][s]);
    }
    for (arm = 0; arm < 4; arm++) mean[arm] /= n;
    p[0] = fsa_wilcoxon_p(diff[0], n);
    p[1] = fsa_wilcoxon_p(diff[1], n);
    p[2] = fsa_wilcoxon_p(diff[2], n);
    fsa_holm(p, 3, padj);
    A(mean[1] < mean[0]);
    A(mean[2] == mean[0]);
    A(padj[0] < 0.05 && padj[2] < 0.05);
    A(padj[1] > 0.5);
    if (err)
        fprintf(err,
                "assay n %d intact %.3f lesion %.3f sham %.3f base %.3f holm %.3g %.3g %.3g\n", n,
                mean[0], mean[1], mean[2], mean[3], padj[0], padj[1], padj[2]);
    return fails;
#undef A
}

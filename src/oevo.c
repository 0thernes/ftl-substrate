#include "fsa.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Fixed-size Moran world. Selection and drift use the same N, the same
   mutation, and the same victim rule. Only the parent draw differs.
   Metrics are allowed to come out at zero. */

#define OEV_LOCI 8
#define OEV_TAB 65536

typedef struct {
    uint8_t g[OEV_LOCI];
    uint32_t id;
    uint32_t parent;
    uint16_t gen;
    uint16_t x, y;
} OevInd;

typedef struct {
    double fitness;
    double entropy;
    double behavior;
    double activity;
    double change;
    double novelty;
    double complexity;
    double ecology;
    double depth;
    double branching;
    int pop;
} OevScore;

typedef struct {
    uint32_t hash;
    uint32_t first, last, sum;
    int used;
} OevSlot;

static uint32_t rnd(uint32_t seed, uint32_t n, uint32_t draw) {
    return fsa_philox_u32(seed, FSA_DOM_WORLD, 1, 0, n, FSA_PUR_DRAW, draw);
}

static int circ(int a, int b) {
    int d = a - b;
    if (d < 0) d = -d;
    if (d > 128) d = 256 - d;
    return d;
}

static int fitness_of(const uint8_t *g, const uint8_t *target) {
    int s = 1, i;
    for (i = 0; i < OEV_LOCI; i++) s += 255 - circ(g[i], target[i]);
    return s;
}

static uint32_t ghash(const uint8_t *g) {
    uint32_t h = 2166136261u;
    int i;
    for (i = 0; i < OEV_LOCI; i++) {
        h ^= g[i];
        h *= 16777619u;
    }
    return h;
}

static OevSlot *slot_get(OevSlot *tab, uint32_t h, int alloc) {
    uint32_t i = h & (OEV_TAB - 1);
    uint32_t n;
    for (n = 0; n < OEV_TAB; n++) {
        OevSlot *s = &tab[i];
        if (!s->used) {
            if (!alloc) return 0;
            s->used = 1;
            s->hash = h;
            s->first = s->last = s->sum = 0;
            return s;
        }
        if (s->hash == h) return s;
        i = (i + 1) & (OEV_TAB - 1);
    }
    return 0;
}

static double shannon(const int *cnt, int n, int total) {
    double h = 0;
    int i;
    if (total <= 0) return 0;
    for (i = 0; i < n; i++) {
        if (!cnt[i]) continue;
        double p = (double)cnt[i] / (double)total;
        h -= p * log(p);
    }
    return h;
}

static int run_arm(uint32_t seed, int selection, int N, int T, int side, OevScore *out) {
    OevInd *pop;
    uint32_t *parent;
    uint16_t *gen;
    uint8_t *snap;
    OevSlot *tab;
    uint8_t target[OEV_LOCI];
    int i, t, samples = 0;
    int side_n = side > 0 ? side : 64;
    int cells = side_n * side_n;
    double fit_acc = 0;
    int fit_n = 0;
    int alive;
    if (N > cells) return -1;
    pop = (OevInd *)calloc((size_t)N, sizeof(OevInd));
    parent = (uint32_t *)calloc((size_t)T + (size_t)N + 2, sizeof(uint32_t));
    gen = (uint16_t *)calloc((size_t)T + (size_t)N + 2, sizeof(uint16_t));
    snap = (uint8_t *)calloc((size_t)N * OEV_LOCI, 1);
    tab = (OevSlot *)calloc(OEV_TAB, sizeof(OevSlot));
    if (!pop || !parent || !gen || !snap || !tab) {
        free(pop);
        free(parent);
        free(gen);
        free(snap);
        free(tab);
        return -1;
    }
    for (i = 0; i < OEV_LOCI; i++) target[i] = (uint8_t)(rnd(seed, 1, (uint32_t)i) & 255);
    for (i = 0; i < N; i++) {
        int L;
        pop[i].id = (uint32_t)(i + 1);
        pop[i].parent = 0;
        pop[i].gen = 1;
        pop[i].x = (uint16_t)(i % side_n);
        pop[i].y = (uint16_t)((i / side_n) % side_n);
        parent[pop[i].id] = 0;
        gen[pop[i].id] = 1;
        for (L = 0; L < OEV_LOCI; L++)
            pop[i].g[L] = (uint8_t)(rnd(seed, (uint32_t)(i + 2), (uint32_t)L) & 255);
    }
    for (t = 0; t < T; t++) {
        int victim = (int)(rnd(seed, (uint32_t)(t + 3), 9) % (uint32_t)N);
        int pi;
        uint32_t nid;
        if ((t % 20000) == 19999) target[t / 20000 % OEV_LOCI] = (uint8_t)(target[t / 20000 % OEV_LOCI] + 24);
        if (selection) {
            int best = 0, bf = -1, k;
            for (k = 0; k < 8; k++) {
                int j = (int)(rnd(seed, (uint32_t)(t + 3), (uint32_t)(20 + k)) % (uint32_t)N);
                int f = fitness_of(pop[j].g, target);
                if (f > bf) {
                    bf = f;
                    best = j;
                }
            }
            pi = best;
        } else {
            pi = (int)(rnd(seed, (uint32_t)(t + 3), 40) % (uint32_t)N);
        }
        nid = (uint32_t)(N + 1 + t);
        parent[nid] = pop[pi].id;
        gen[nid] = (uint16_t)(pop[pi].gen + 1);
        {
            OevInd child = pop[pi];
            int L = (int)(rnd(seed, (uint32_t)(t + 3), 50) % OEV_LOCI);
            uint32_t coin = rnd(seed, (uint32_t)(t + 3), 51);
            child.id = nid;
            child.parent = pop[pi].id;
            child.gen = (uint16_t)(pop[pi].gen + 1);
            child.x = pop[victim].x;
            child.y = pop[victim].y;
            if ((coin % 20u) == 0) child.g[L] = (uint8_t)(child.g[L] + (uint8_t)(1 + (coin & 7u)));
            pop[victim] = child;
        }
        if (t == T - 2000) {
            for (i = 0; i < N; i++) memcpy(snap + (size_t)i * OEV_LOCI, pop[i].g, OEV_LOCI);
        }
        if ((t % 2000) == 1999) {
            int c;
            for (c = 0; c < N; c++) {
                uint32_t h = ghash(pop[c].g);
                OevSlot *s = slot_get(tab, h, 1);
                if (!s) continue;
                if (s->sum == 0) s->first = (uint32_t)samples;
                s->last = (uint32_t)samples;
                s->sum++;
            }
            samples++;
            fit_n++;
            for (c = 0; c < N; c++) fit_acc += fitness_of(pop[c].g, target);
        }
    }
    alive = N;
    out->pop = alive;
    out->fitness = fit_n ? fit_acc / ((double)fit_n * (double)N) : 0;
    {
        OevSlot *live = (OevSlot *)calloc(OEV_TAB, sizeof(OevSlot));
        double h = 0;
        int s, kinds = 0;
        if (live) {
            for (i = 0; i < N; i++) {
                OevSlot *sl = slot_get(live, ghash(pop[i].g), 1);
                if (sl) sl->sum++;
            }
            for (s = 0; s < OEV_TAB; s++) {
                if (!live[s].used || !live[s].sum) continue;
                {
                    double p = (double)live[s].sum / (double)N;
                    h -= p * log(p);
                    kinds++;
                }
            }
            free(live);
        }
        out->entropy = h;
        (void)kinds;
    }
    {
        int beh[16];
        memset(beh, 0, sizeof beh);
        for (i = 0; i < N; i++) {
            int b = (pop[i].g[0] >> 4) & 15;
            beh[b]++;
        }
        out->behavior = shannon(beh, 16, N);
    }
    {
        double act = 0;
        int s;
        for (s = 0; s < OEV_TAB; s++) {
            if (!tab[s].used || tab[s].sum == 0) continue;
            {
                double pers = (double)(tab[s].last - tab[s].first + 1);
                double freq = (double)tab[s].sum / (pers * (double)N);
                if (freq > 0.01) act += pers * freq;
            }
        }
        out->activity = act;
    }
    {
        double now[OEV_LOCI], then[OEV_LOCI], acc = 0;
        int L;
        for (L = 0; L < OEV_LOCI; L++) now[L] = then[L] = 0;
        for (i = 0; i < N; i++) {
            for (L = 0; L < OEV_LOCI; L++) {
                now[L] += pop[i].g[L];
                then[L] += snap[(size_t)i * OEV_LOCI + L];
            }
        }
        for (L = 0; L < OEV_LOCI; L++) {
            double d = now[L] / (double)N - then[L] / (double)N;
            if (d < 0) d = -d;
            acc += d;
        }
        out->change = acc / OEV_LOCI;
    }
    {
        int novel = 0, eco = 0;
        int seen_mark[1024];
        memset(seen_mark, 0, sizeof seen_mark);
        for (i = 0; i < N; i++) {
            uint32_t h = ghash(pop[i].g) & 1023;
            /* novelty: living hash was not in the initial snapshot bucket.
               This under-counts collisions. It can still be zero. */
            (void)h;
        }
        for (i = 0; i < N; i++) {
            int found = 0, j;
            for (j = 0; j < N; j++) {
                if (memcmp(pop[i].g, snap + (size_t)j * OEV_LOCI, OEV_LOCI) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) novel++;
            seen_mark[ghash(pop[i].g) & 1023]++;
        }
        for (i = 0; i < 1024; i++)
            if (seen_mark[i] * 100 >= N) eco++;
        out->novelty = (double)novel / (double)N;
        out->ecology = (double)eco;
    }
    {
        double acc = 0;
        for (i = 0; i < OEV_LOCI; i++) {
            int cnt[256];
            int a;
            memset(cnt, 0, sizeof cnt);
            for (a = 0; a < N; a++) cnt[pop[a].g[i]]++;
            acc += shannon(cnt, 256, N);
        }
        out->complexity = acc / OEV_LOCI;
    }
    {
        /* Immediate branching: living individuals that share a parent with
           another living individual. Depth is the longest birth chain.
           Both can be zero. Walking every ancestor of every individual is
           not required for that pair of numbers. */
        uint32_t *pars = (uint32_t *)malloc((size_t)N * sizeof(uint32_t));
        int branches = 0;
        double maxg = 0;
        if (pars) {
            for (i = 0; i < N; i++) {
                pars[i] = pop[i].parent;
                if (pop[i].gen > maxg) maxg = pop[i].gen;
            }
            for (i = 0; i < N; i++) {
                int j, sib = 0;
                if (!pars[i]) continue;
                for (j = i + 1; j < N; j++)
                    if (pars[j] == pars[i]) sib = 1;
                if (sib) branches++;
            }
            free(pars);
        }
        out->depth = maxg;
        out->branching = (double)branches / (double)N;
    }
    (void)cells;
    free(pop);
    free(parent);
    free(gen);
    free(snap);
    free(tab);
    return 0;
}

int fsa_oevo_report(FILE *out) {
    static const uint32_t seeds[] = {11, 23, 41, 59, 73, 89, 101, 127};
    double diff_fit[8], diff_act[8], diff_ent[8], diff_beh[8], diff_dep[8], diff_br[8];
    double diff_ch[8], diff_nov[8], diff_cx[8], diff_eco[8];
    double p[6], padj[6];
    int s, better = 0;
    if (!out) out = stdout;
    fprintf(out, "oevo N 4096 ticks 1000000 world 64x64 seeds 8\n");
    for (s = 0; s < 8; s++) {
        OevScore sel, dr;
        if (run_arm(seeds[s], 1, 4096, 1000000, 64, &sel)) return 1;
        if (run_arm(seeds[s], 0, 4096, 1000000, 64, &dr)) return 1;
        diff_fit[s] = sel.fitness - dr.fitness;
        diff_act[s] = sel.activity - dr.activity;
        diff_ent[s] = dr.entropy - sel.entropy; /* drift should be more mixed */
        diff_beh[s] = dr.behavior - sel.behavior;
        diff_dep[s] = sel.depth - dr.depth;
        diff_br[s] = sel.branching - dr.branching;
        diff_ch[s] = sel.change - dr.change;
        diff_nov[s] = sel.novelty - dr.novelty;
        diff_cx[s] = sel.complexity - dr.complexity;
        diff_eco[s] = sel.ecology - dr.ecology;
        if (sel.pop != 4096 || dr.pop != 4096) return 1;
        fprintf(out,
                "seed %u sel_fit %.2f dr_fit %.2f sel_act %.3f dr_act %.3f sel_H %.3f dr_H %.3f "
                "sel_beh %.3f dr_beh %.3f depth %.0f/%.0f branch %.3f/%.3f change %.3f/%.3f "
                "novel %.3f/%.3f complex %.3f/%.3f eco %.0f/%.0f\n",
                seeds[s], sel.fitness, dr.fitness, sel.activity, dr.activity, sel.entropy, dr.entropy,
                sel.behavior, dr.behavior, sel.depth, dr.depth, sel.branching, dr.branching, sel.change,
                dr.change, sel.novelty, dr.novelty, sel.complexity, dr.complexity, sel.ecology, dr.ecology);
    }
    p[0] = fsa_wilcoxon_p(diff_fit, 8);
    p[1] = fsa_wilcoxon_p(diff_act, 8);
    p[2] = fsa_wilcoxon_p(diff_ent, 8);
    p[3] = fsa_wilcoxon_p(diff_beh, 8);
    p[4] = fsa_wilcoxon_p(diff_dep, 8);
    p[5] = fsa_wilcoxon_p(diff_br, 8);
    fsa_holm(p, 6, padj);
    for (s = 0; s < 8; s++)
        if (diff_fit[s] > 0) better++;
    fprintf(out, "wilcoxon holm fit %.3g act %.3g entropy %.3g behavior %.3g depth %.3g branch %.3g\n",
            padj[0], padj[1], padj[2], padj[3], padj[4], padj[5]);
    fprintf(out, "change mean sel-dr %.3f novelty %.3f complexity %.3f ecology %.3f\n",
            (diff_ch[0] + diff_ch[1] + diff_ch[2] + diff_ch[3] + diff_ch[4] + diff_ch[5] + diff_ch[6] +
             diff_ch[7]) /
                8.0,
            (diff_nov[0] + diff_nov[1] + diff_nov[2] + diff_nov[3] + diff_nov[4] + diff_nov[5] +
             diff_nov[6] + diff_nov[7]) /
                8.0,
            (diff_cx[0] + diff_cx[1] + diff_cx[2] + diff_cx[3] + diff_cx[4] + diff_cx[5] + diff_cx[6] +
             diff_cx[7]) /
                8.0,
            (diff_eco[0] + diff_eco[1] + diff_eco[2] + diff_eco[3] + diff_eco[4] + diff_eco[5] +
             diff_eco[6] + diff_eco[7]) /
                8.0);
    fprintf(out, "seeds fitness sel>dr %d/8\n", better);
    return 0;
}

int fsa_oevo_selftest(FILE *err) {
    OevScore sel, dr;
    int fails = 0;
    if (run_arm(11, 1, 512, 20000, 32, &sel) || run_arm(11, 0, 512, 20000, 32, &dr)) return 1;
    if (sel.pop != 512 || dr.pop != 512) {
        fprintf(err ? err : stderr, "oevo FAIL pop %d %d\n", sel.pop, dr.pop);
        fails++;
    }
    if (!(sel.fitness > dr.fitness)) {
        fprintf(err ? err : stderr, "oevo FAIL fit %.2f %.2f\n", sel.fitness, dr.fitness);
        fails++;
    }
    if (!(sel.entropy >= 0 && dr.entropy >= 0 && sel.activity >= 0 && dr.activity >= 0)) {
        fprintf(err ? err : stderr, "oevo FAIL metric sign\n");
        fails++;
    }
    if (err)
        fprintf(err, "oevo short sel_fit %.2f dr_fit %.2f sel_H %.3f dr_H %.3f act %.3f/%.3f depth %.0f/%.0f\n",
                sel.fitness, dr.fitness, sel.entropy, dr.entropy, sel.activity, dr.activity, sel.depth,
                dr.depth);
    return fails;
}

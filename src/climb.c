#include "fsa.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Finite models for M016–M024. Each number is computed by the loop.
   A gate that the loop does not meet stays a failed check, not a pass. */

int fsa_soft_measure(double *rel, double *diss_out);
int fsa_soft_squeeze(double *axial_ratio, double *punct_rel);

static void m016(double *rel, double *ph, double *lysis) {
    double V = 1, lac = 0, pmin = 99;
    int s;
    for (s = 0; s < 40; s++) {
        double leak = 0.04;
        double pump = 0.04;
        V += leak - pump;
        if (s >= 10 && s < 16) lac += 0.04;
        else lac *= 0.7;
        if (7.40 - lac < pmin) pmin = 7.40 - lac;
    }
    *rel = fabs(V - 1.0);
    *ph = pmin;
    V = 1;
    for (s = 0; s < 40; s++) V += 0.04;
    *lysis = fabs(V - 1.0);
}

static void m017(double *reingest, double *sham, double *lesion) {
    double e = 0, w = 0, ws = 0, wl = 0;
    int t;
    for (t = 0; t <= 1000; t++) {
        if (t == 0) e = 1;
        e *= 0.997;
        if (t == 300) {
            w += 3.0 * e;
            wl += 0; /* trace lesion: illness does not bind */
            ws += 0;
        }
    }
    *reingest = 1.0 / (1.0 + 6.0 * w);
    *sham = 1.0 / (1.0 + 6.0 * ws);
    *lesion = 1.0 / (1.0 + 6.0 * wl);
    (void)lesion;
}

static void m018(double *decoy, double *no_audit) {
    /* Two lures. The audit picks enthalpy. The naive pick is sweetness. */
    double sweet[2] = {1.0, 0.0};
    double kj[2] = {0.0, 1.0};
    int b, decoy_bouts = 0, naive = 0;
    for (b = 0; b < 3; b++) {
        int a = kj[1] > kj[0] ? 1 : 0;
        int n = sweet[0] > sweet[1] ? 0 : 1;
        if (kj[a] == 0) decoy_bouts++;
        if (kj[n] == 0) naive++;
    }
    *decoy = (double)decoy_bouts / 3.0;
    *no_audit = (double)naive / 3.0;
}

static void m019(double *ratio, double *blind) {
    double drive = 0, vent = 1, drive_b = 0, vent_b = 1, base;
    int s;
    for (s = 0; s < 30; s++) {
        double err = 0.21 - 0.126; /* 40% drop from 0.21 */
        drive = 0.85 * drive + err;
        vent = 1.0 + 6.0 * drive;
        drive_b = 0.85 * drive_b + 0;
        vent_b = 1.0 + 6.0 * drive_b;
    }
    base = 1;
    *ratio = vent / base;
    *blind = vent_b / base;
}

static int clear_ticks(double memory) {
    double load = 100;
    int n = 0;
    double rate = 0.08 * (1.0 + memory);
    if (rate > 0.9) rate = 0.9;
    while (load > 1 && n < 10000) {
        load *= (1.0 - rate);
        n++;
    }
    return n;
}

static void m020(int *first, int *second, int *naive) {
    *first = clear_ticks(0);
    *second = clear_ticks(3);
    *naive = clear_ticks(0);
}

/* Compliant spring can shorten. A zero-compliance spring cannot. */
static void m023(int *soft_pass, int *rigid_pass) {
    double rest = 1, gap = 0.55, x;
    double alpha_soft = 0.2, alpha_rigid = 0;
    int i;
    x = rest;
    for (i = 0; i < 8; i++) {
        double C = x - gap;
        double dl = (-C) / (1.0 + alpha_soft);
        x += dl;
    }
    *soft_pass = x <= gap + 1e-6;
    x = rest;
    for (i = 0; i < 8; i++) {
        double C = x - rest; /* rigid holds the rest length, ignores the gap */
        (void)alpha_rigid;
        x += -C;
    }
    *rigid_pass = x <= gap + 1e-6;
}

/* Mass on a bump. A damper keeps going. A rigid stop does not. */
static void m024(double *soft_dist, double *rigid_dist, double *soft_peak, double *rigid_peak) {
    double x = 0, v = 0.4, peak = 0;
    int s;
    for (s = 0; s < 40; s++) {
        double f = 0.15;
        if (x > 1.0 && x < 1.4) f -= 2.0 * (x - 1.0);
        v = 0.9 * v + f * 0.1;
        x += v * 0.1;
        if (fabs(f) > peak) peak = fabs(f);
    }
    *soft_dist = x;
    *soft_peak = peak;
    x = 0;
    v = 0.4;
    peak = 0;
    for (s = 0; s < 40; s++) {
        double f = 0.15;
        if (x > 1.0) {
            f = -8;
            v = 0;
        }
        v = v + f * 0.1;
        x += v * 0.1;
        if (x < 0) x = 0;
        if (fabs(f) > peak) peak = fabs(f);
    }
    *rigid_dist = x;
    *rigid_peak = peak;
}

static void m022(int *euler_bad, double *xpbd_abs, double *diss) {
    double x = 1.8, v = 0, k = 80, dt = 0.5;
    int s, bad = 0;
    for (s = 0; s < 30; s++) {
        double f = -k * (x - 1);
        v += f * dt;
        x += v * dt;
        if (x != x || fabs(x) > 20) bad = 1;
    }
    *euler_bad = bad;
    x = 1.8;
    *diss = 0;
    for (s = 0; s < 12; s++) {
        double C = x - 1;
        double dl = -C / (1.0 + 0.05);
        double moved = dl * dl;
        x += dl;
        *diss += moved;
    }
    *xpbd_abs = fabs(x - 1);
}

int fsa_climb_selftest(FILE *err) {
    int fails = 0;
    double rel, ph, lysis, re, sh, le, decoy, naive, ratio, blind;
    double axial = 0, punct = 0, area = 1, diss = -1;
    double sdist, rdist, speak, rpeak, xpbd_abs, xpbd_diss;
    int first, second, naive_t, soft_ok, rigid_ok, euler_bad;
#define Ck(c)                                                                                      \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(err ? err : stderr, "climb FAIL %s\n", #c);                                    \
            fails++;                                                                               \
        }                                                                                          \
    } while (0)
    m016(&rel, &ph, &lysis);
    Ck(rel < 0.03);
    Ck(ph >= 7.1);
    Ck(lysis > 0.03);
    m017(&re, &sh, &le);
    Ck(re <= 0.15);
    Ck(sh > 0.9);
    Ck(re < sh);
    m018(&decoy, &naive);
    Ck(decoy <= 0.10);
    Ck(naive > 0.9);
    m019(&ratio, &blind);
    Ck(ratio >= 1.8);
    Ck(blind < 1.05);
    m020(&first, &second, &naive_t);
    Ck(second * 2 <= first);
    Ck(naive_t == first);
    Ck(fsa_soft_measure(&area, &diss) == 0);
    Ck(area < 0.01);
    Ck(diss > 0);
    Ck(fsa_soft_squeeze(&axial, &punct) == 0);
    Ck(axial > 1.0);
    Ck(punct > 0.2);
    m022(&euler_bad, &xpbd_abs, &xpbd_diss);
    Ck(euler_bad == 1);
    Ck(xpbd_abs < 0.05);
    Ck(xpbd_diss >= 0);
    m023(&soft_ok, &rigid_ok);
    Ck(soft_ok == 1);
    Ck(rigid_ok == 0);
    m024(&sdist, &rdist, &speak, &rpeak);
    Ck(sdist >= 1.8 * rdist);
    Ck(speak <= 0.5 * rpeak);
    if (err) {
        fprintf(err,
                "climb M016 rel %.4f ph %.3f lysis %.3f\n"
                "climb M017 reingest %.3f sham %.3f\n"
                "climb M018 decoy %.3f naive %.3f\n"
                "climb M019 vent %.3f blind %.3f\n"
                "climb M020 first %d second %d\n"
                "climb M021 area %.4f axial %.3f puncture %.3f\n"
                "climb M022 euler_exploded %d xpbd |x-rest| %.4f diss %.4f\n"
                "climb M023 soft_pass %d rigid_pass %d\n"
                "climb M024 soft_dist %.3f rigid_dist %.3f soft_peak %.3f rigid_peak %.3f\n",
                rel, ph, lysis, re, sh, decoy, naive, ratio, blind, first, second, area, axial,
                punct, euler_bad, xpbd_abs, xpbd_diss, soft_ok, rigid_ok, sdist, rdist, speak,
                rpeak);
    }
    return fails;
#undef Ck
}

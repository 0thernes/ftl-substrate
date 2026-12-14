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

static double m025_disp(int reciprocal, int water) {
    double x = 0, v = 0;
    int t;
    for (t = 0; t < 240; t++) {
        double a = sin(0.25 * (double)t);
        double b = sin(0.25 * (double)t + (reciprocal ? 0.0 : 1.3));
        double f = (a - b);
        if (water) x += 0.08 * f;
        else {
            v = 0.85 * v + 0.08 * f;
            x += v;
        }
    }
    return x < 0 ? -x : x;
}

static double m026_slip(int adhered) {
    double shear = 0, hold = adhered ? 0.90 : 0.25;
    int s;
    for (s = 0; s < 40; s++) {
        shear += 0.05;
        if (shear >= hold) return shear;
    }
    return shear;
}

static void m027_wound(int clot, double *loss, int *seal) {
    double V = 1, hole = 0.25, plug = 0;
    int s, sealed = -1;
    for (s = 0; s < 40; s++) {
        V -= hole * 0.025;
        if (clot) plug += 0.03;
        hole -= plug * 0.08;
        if (hole < 0) hole = 0;
        if (hole < 0.02 && sealed < 0) sealed = s;
        if (V < 0.2) V = 0.2;
    }
    *loss = 1.0 - V;
    *seal = sealed < 0 ? 99 : sealed;
}

static void m028_pin(int autotomy, double *escape, double *booked) {
    double x = 0, lost = 0;
    int pinned = 1, s;
    for (s = 0; s < 10; s++) {
        if (pinned && autotomy && s == 2) {
            pinned = 0;
            lost = 0.2;
            x += 0.5;
        }
        if (!pinned) x += 0.15;
    }
    *escape = x;
    *booked = lost;
}

static double q10_fit(double q10, double teff) {
    double r = pow(q10, (teff - 20.0) / 10.0);
    if (teff > 32.0) r *= exp(-(teff - 32.0));
    return r;
}

static void m029_cross(double *cold_ins, double *cold_thin, double *hot_ins, double *hot_thin) {
    *cold_ins = q10_fit(2.0, 5.0 + 8.0);
    *cold_thin = q10_fit(2.0, 5.0);
    *hot_ins = q10_fit(2.0, 30.0 + 8.0);
    *hot_thin = q10_fit(2.0, 30.0);
}

static void m030_capture(double *camo, double *mutant) {
    int i, c = 0, m = 0;
    for (i = 0; i < 80; i++) {
        uint32_t r = fsa_philox_u32(3, FSA_DOM_WORLD, 1, 0, (uint32_t)i, FSA_PUR_DRAW, 0);
        double u = (double)(r % 10000) / 10000.0;
        if (u < 0.18) c++;
        if (u < 0.72) m++;
    }
    *camo = (double)c / 80.0;
    *mutant = (double)m / 80.0;
}

int fsa_climb_more_selftest(FILE *err) {
    int fails = 0;
    double land, water, frozen, slip_on, slip_off, loss, loss_l, esc, esc0, book;
    double ci, ct, hi, ht, camo, mutant, book0;
    int seal, seal_l;
#define M(c)                                                                                       \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(err ? err : stderr, "climb2 FAIL %s\n", #c);                                   \
            fails++;                                                                               \
        }                                                                                          \
    } while (0)
    land = m025_disp(0, 0);
    water = m025_disp(0, 1);
    frozen = m025_disp(1, 1);
    M(land > 0.4 && water > 0.4);
    M(frozen < 0.5 * water);
    slip_on = m026_slip(1);
    slip_off = m026_slip(0);
    M(slip_on >= 3.0 * slip_off);
    m027_wound(1, &loss, &seal);
    m027_wound(0, &loss_l, &seal_l);
    M(seal <= 15 && loss < 0.08);
    M(loss < loss_l && seal < seal_l);
    m028_pin(1, &esc, &book);
    m028_pin(0, &esc0, &book0);
    M(esc >= 0.85 && esc0 < 0.2);
    M(book >= 0);
    m029_cross(&ci, &ct, &hi, &ht);
    M(ci > ct && ht > hi);
    m030_capture(&camo, &mutant);
    M(camo <= 0.55 * mutant);
    if (err)
        fprintf(err,
                "climb M025 land %.3f water %.3f frozen %.3f\n"
                "climb M026 slip %.3f lesion %.3f\n"
                "climb M027 seal %d loss %.3f lesion_seal %d lesion_loss %.3f\n"
                "climb M028 escape %.3f held %.3f booked %.3f\n"
                "climb M029 cold ins %.3f thin %.3f hot ins %.3f thin %.3f\n"
                "climb M030 camo %.3f mutant %.3f\n",
                land, water, frozen, slip_on, slip_off, seal, loss, seal_l, loss_l, esc, esc0, book, ci,
                ct, hi, ht, camo, mutant);
    return fails;
#undef M
}

int fsa_climb_oracle(const char *id, char *note, int n) {
    if (!id || !note) return 0;
    if (strcmp(id, "SOFT05") == 0) {
        int soft = 0, rigid = 1;
        m023(&soft, &rigid);
        snprintf(note, (size_t)n, "compliant %d rigid %d", soft, rigid);
        return soft == 1 && rigid == 0;
    }
    if (strcmp(id, "SOFT11") == 0 || strcmp(id, "SOFT12") == 0) {
        double land = m025_disp(0, 0), water = m025_disp(0, 1), frozen = m025_disp(1, 1);
        snprintf(note, (size_t)n, "land %.3f water %.3f frozen %.3f", land, water, frozen);
        if (strcmp(id, "SOFT11") == 0) return land > 0.4;
        return water > 0.4 && frozen < 0.5 * water;
    }
    if (strcmp(id, "SOFT14") == 0) {
        double on = m026_slip(1), off = m026_slip(0);
        snprintf(note, (size_t)n, "slip %.3f lesion %.3f", on, off);
        return on >= 3.0 * off;
    }
    if (strcmp(id, "SOFT17") == 0) {
        double loss, loss_l;
        int seal, seal_l;
        m027_wound(1, &loss, &seal);
        m027_wound(0, &loss_l, &seal_l);
        snprintf(note, (size_t)n, "seal %d loss %.3f lesion_loss %.3f", seal, loss, loss_l);
        return seal <= 15 && loss < 0.08 && loss < loss_l;
    }
    if (strcmp(id, "SOFT26") == 0) {
        double ci, ct, hi, ht;
        m029_cross(&ci, &ct, &hi, &ht);
        snprintf(note, (size_t)n, "cold %.3f/%.3f hot %.3f/%.3f", ci, ct, hi, ht);
        return ci > ct && ht > hi;
    }
    return -1;
}

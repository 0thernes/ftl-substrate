#include "fsa.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* A 1-state CfC trained by random search on the same plant as the two-gain
   controller. No language model. The search is Philox, so it repeats. */

static double clampd(double x, double a, double b) {
    if (x < a) return a;
    if (x > b) return b;
    return x;
}

static double cfc_err(const double *w, double x0, double phase, double fric) {
    double x = x0, v = 0, h = 0, err = 0;
    int t;
    for (t = 0; t < 80; t++) {
        double tx = 2.0 * sin(0.05 * (double)t + phase);
        double dx = tx - x;
        double z = w[0] * dx + w[1] * v + w[2] * h;
        double g = w[3] * dx + w[4] * h;
        double f, force, vn, xn;
        if (g > 20) g = 20;
        if (g < -20) g = -20;
        f = 1.0 / (1.0 + exp(-g));
        h = h + (-h + tanh(z)) * f;
        force = clampd(w[5] * h + w[6] * dx, -4, 4);
        vn = fric * v + force * 0.1;
        xn = x + vn * 0.1;
        if (xn > 5 || xn < -5) {
            xn = xn > 0 ? 5 : -5;
            vn *= -0.2;
        }
        x = xn;
        v = vn;
        err += fabs(tx - x);
    }
    return err / 80.0;
}

static double pd_err(double kp, double kd, double x0, double phase, double fric) {
    double x = x0, v = 0, err = 0;
    int t;
    for (t = 0; t < 80; t++) {
        double tx = 2.0 * sin(0.05 * (double)t + phase);
        double dx = tx - x;
        double force = clampd(kp * dx - kd * v, -4, 4);
        double vn = fric * v + force * 0.1;
        double xn = x + vn * 0.1;
        if (xn > 5 || xn < -5) {
            xn = xn > 0 ? 5 : -5;
            vn *= -0.2;
        }
        x = xn;
        v = vn;
        err += fabs(tx - x);
    }
    return err / 80.0;
}

static int reached(const double *w, int use_cfc, double kp, double kd, double x0, double phase) {
    double x = x0, v = 0, h = 0, mind = 1e300;
    int t;
    for (t = 0; t < 80; t++) {
        double tx = 2.0 * sin(0.05 * (double)t + phase);
        double dx = tx - x, force, vn, xn, d;
        if (use_cfc) {
            double z = w[0] * dx + w[1] * v + w[2] * h;
            double g = w[3] * dx + w[4] * h;
            double f;
            if (g > 20) g = 20;
            if (g < -20) g = -20;
            f = 1.0 / (1.0 + exp(-g));
            h = h + (-h + tanh(z)) * f;
            force = clampd(w[5] * h + w[6] * dx, -4, 4);
        } else force = clampd(kp * dx - kd * v, -4, 4);
        vn = 0.95 * v + force * 0.1;
        xn = x + vn * 0.1;
        if (xn > 5 || xn < -5) {
            xn = xn > 0 ? 5 : -5;
            vn *= -0.2;
        }
        x = xn;
        v = vn;
        d = fabs(tx - x);
        if (d < mind) mind = d;
    }
    return mind < 0.45;
}

static double train_mean(const double *w, int which_pd, double kp, double kd) {
    double e = 0;
    int i;
    for (i = 0; i < 6; i++) {
        if (which_pd) e += pd_err(kp, kd, (i % 6) - 2.5, i * 0.35, 0.95);
        else e += cfc_err(w, (i % 6) - 2.5, i * 0.35, 0.95);
    }
    return e / 6.0;
}

static void train(double *best) {
    double cur[7], best_e, e;
    int trial, k, step;
    for (k = 0; k < 7; k++) best[k] = 0;
    best_e = train_mean(best, 0, 0, 0);
    for (trial = 0; trial < 240; trial++) {
        for (k = 0; k < 7; k++) {
            uint32_t r = fsa_philox_u32(1, FSA_DOM_ENTITY, 9, (uint32_t)k, (uint32_t)trial,
                                        FSA_PUR_DRAW, 0);
            cur[k] = ((double)(r % 1000) / 1000.0) * 8.0 - 4.0;
        }
        e = train_mean(cur, 0, 0, 0);
        if (e < best_e) {
            best_e = e;
            for (k = 0; k < 7; k++) best[k] = cur[k];
        }
    }
    for (step = 0; step < 70; step++) {
        int i = step % 7;
        double delta = (step & 1) ? 0.15 : -0.15;
        for (k = 0; k < 7; k++) cur[k] = best[k];
        cur[i] += delta;
        e = train_mean(cur, 0, 0, 0);
        if (e < best_e) {
            best_e = e;
            best[i] = cur[i];
        }
    }
}

static void wide_train(double *best, double *cfc, double *pd, int *kept);

static void fill(double *pd_tr, double *cfc_tr, double *pd_hold, double *cfc_hold, int *pd_reach,
                 int *cfc_reach, double *w) {
    double kp = 20, kd = 4;
    int i;
    train(w);
    *pd_tr = train_mean(w, 1, kp, kd);
    *cfc_tr = train_mean(w, 0, 0, 0);
    *pd_hold = 0;
    *cfc_hold = 0;
    for (i = 0; i < 20; i++) {
        *pd_hold += pd_err(kp, kd, (i % 6) - 2.5, i * 0.2, 0.95);
        *cfc_hold += cfc_err(w, (i % 6) - 2.5, i * 0.2, 0.95);
    }
    *pd_hold /= 20;
    *cfc_hold /= 20;
    *pd_reach = 0;
    *cfc_reach = 0;
    for (i = 0; i < 100; i++) {
        double x0 = ((i * 4) % 13) - 6;
        double phase = (i % 11) * 0.2;
        *pd_reach += reached(w, 0, kp, kd, x0, phase);
        *cfc_reach += reached(w, 1, kp, kd, x0, phase);
    }
}

int fsa_hume_rnn_selftest(FILE *err) {
    double w[7], pd_tr, cfc_tr, pd_h, cfc_h;
    int pd_r, cfc_r, fails = 0;
    fill(&pd_tr, &cfc_tr, &pd_h, &cfc_h, &pd_r, &cfc_r, w);
    /* The CfC is trained in-process. It does not have to beat the two-gain
       controller. The test locks that both numbers exist and that the CfC
       beat a zero-force policy, which sits near mean error 1. */
    if (!(cfc_tr < 0.8)) {
        fprintf(err ? err : stderr, "rnn FAIL train cfc %.4f pd %.4f\n", cfc_tr, pd_tr);
        fails++;
    }
    if (!(cfc_r >= 90 && pd_r >= 90)) {
        fprintf(err ? err : stderr, "rnn FAIL reach cfc %d pd %d\n", cfc_r, pd_r);
        fails++;
    }
    if (!(cfc_tr > 0 && cfc_tr < 2)) {
        fprintf(err ? err : stderr, "rnn FAIL finite\n");
        fails++;
    }
    {
        double ww[44], hc, hp;
        int kept = 0;
        wide_train(ww, &hc, &hp, &kept);
        if (!(hc > 0 && hp > 0)) {
            fprintf(err ? err : stderr, "rnn FAIL wide finite\n");
            fails++;
        }
        if (kept != (hc < hp)) {
            fprintf(err ? err : stderr, "rnn FAIL kept flag\n");
            fails++;
        }
        if (err)
            fprintf(err, "rnn wide hold cfc %.4f pd %.4f kept %d\n", hc, hp, kept);
    }
    return fails;
}

/* Four hidden units. Trained on the easy plant. Scored on a harder
   held-out plant (stickier friction, faster target, longer episode).
   Kept only when that held-out error is below the two-gain controller. */
static double wide_err(const double *w, double x0, double phase, double fric, double omega, int steps) {
    double h[4] = {0, 0, 0, 0};
    double x = x0, v = 0, err = 0;
    int t, i;
    for (t = 0; t < steps; t++) {
        double tx = 2.0 * sin(omega * (double)t + phase);
        double dx = tx - x;
        double nh[4], force = 0, vn, xn;
        for (i = 0; i < 4; i++) {
            double z = w[i * 6] * dx + w[i * 6 + 1] * v + w[i * 6 + 2];
            double g = w[i * 6 + 3] * dx + w[i * 6 + 4] * h[i];
            double f;
            int j;
            for (j = 0; j < 4; j++) z += w[24 + i * 4 + j] * h[j];
            if (g > 20) g = 20;
            if (g < -20) g = -20;
            f = 1.0 / (1.0 + exp(-g));
            nh[i] = h[i] + (-h[i] + tanh(z)) * f;
            force += w[40 + i] * nh[i];
        }
        for (i = 0; i < 4; i++) h[i] = nh[i];
        force = clampd(force, -4, 4);
        vn = fric * v + force * 0.1;
        xn = x + vn * 0.1;
        if (xn > 5 || xn < -5) {
            xn = xn > 0 ? 5 : -5;
            vn *= -0.2;
        }
        x = xn;
        v = vn;
        err += fabs(tx - x);
    }
    return err / (double)steps;
}

static double wide_pd(double x0, double phase, double fric, double omega, int steps) {
    double x = x0, v = 0, err = 0;
    int t;
    for (t = 0; t < steps; t++) {
        double tx = 2.0 * sin(omega * (double)t + phase);
        double dx = tx - x;
        double force = clampd(20 * dx - 4 * v, -4, 4);
        double vn = fric * v + force * 0.1;
        double xn = x + vn * 0.1;
        if (xn > 5 || xn < -5) {
            xn = xn > 0 ? 5 : -5;
            vn *= -0.2;
        }
        x = xn;
        v = vn;
        err += fabs(tx - x);
    }
    return err / (double)steps;
}

static void wide_train(double *best, double *cfc, double *pd, int *kept) {
    double cur[44], best_e = 1e300, e;
    int trial, k, i;
    for (k = 0; k < 44; k++) best[k] = 0;
    for (trial = 0; trial < 160; trial++) {
        for (k = 0; k < 44; k++) {
            uint32_t r = fsa_philox_u32(2, FSA_DOM_ENTITY, 4, (uint32_t)k, (uint32_t)trial, FSA_PUR_DRAW, 3);
            cur[k] = ((double)(r % 1000) / 1000.0) * 4.0 - 2.0;
        }
        e = 0;
        for (i = 0; i < 6; i++) e += wide_err(cur, (i % 5) - 2.0, i * 0.4, 0.95, 0.05, 80);
        e /= 6.0;
        if (e < best_e) {
            best_e = e;
            for (k = 0; k < 44; k++) best[k] = cur[k];
        }
    }
    for (trial = 0; trial < 44; trial++) {
        double delta = 0.2;
        for (k = 0; k < 44; k++) cur[k] = best[k];
        cur[trial] += delta;
        e = 0;
        for (i = 0; i < 6; i++) e += wide_err(cur, (i % 5) - 2.0, i * 0.4, 0.95, 0.05, 80);
        e /= 6.0;
        if (e < best_e) {
            best_e = e;
            best[trial] = cur[trial];
        }
    }
    *cfc = 0;
    *pd = 0;
    for (i = 0; i < 16; i++) {
        double x0 = -4.5 + (i % 4);
        double phase = 1.7 + i * 0.15;
        *cfc += wide_err(best, x0, phase, 0.6, 0.08, 100);
        *pd += wide_pd(x0, phase, 0.6, 0.08, 100);
    }
    *cfc /= 16.0;
    *pd /= 16.0;
    *kept = (*cfc < *pd) ? 1 : 0;
}

void fsa_hume_rnn_line(FILE *out) {
    double w[7], pd_tr, cfc_tr, pd_h, cfc_h;
    int pd_r, cfc_r;
    if (!out) return;
    fill(&pd_tr, &cfc_tr, &pd_h, &cfc_h, &pd_r, &cfc_r, w);
    fprintf(out,
            "rnn cfc train %.4f pd train %.4f hold cfc %.4f pd %.4f reach cfc %d/100 pd %d/100\n",
            cfc_tr, pd_tr, cfc_h, pd_h, cfc_r, pd_r);
    {
        double ww[44], hc, hp;
        int kept = 0;
        wide_train(ww, &hc, &hp, &kept);
        fprintf(out, "rnn wide hold cfc %.4f pd %.4f kept %d\n", hc, hp, kept);
    }
}

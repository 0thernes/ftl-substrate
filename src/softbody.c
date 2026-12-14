#include "fsa.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* XPBD hydrostatic loop and a small typed sensory bus.
   M016+ from the clean-slate list is not all here. This is SOFT01/SOFT02
   and a four-channel bus (LIFE-L034 subset), not a mesh creature. */

#define SOFT_N 6

static double poly_area(const double *x, const double *y) {
    double a = 0;
    int i;
    for (i = 0; i < SOFT_N; i++) {
        int j = (i + 1) % SOFT_N;
        a += x[i] * y[j] - x[j] * y[i];
    }
    return 0.5 * a;
}

static int xpbd_settle(double *x, double *y, double rest, double A0, double dt, int iters,
                       double *diss) {
    double lambda_e[SOFT_N];
    double lambda_a = 0;
    double alpha = 0.0 / (dt * dt); /* compliance 0, so alpha_tilde is 0 */
    double moved2 = 0;
    int k, i;
    for (i = 0; i < SOFT_N; i++) lambda_e[i] = 0;
    for (k = 0; k < iters; k++) {
        for (i = 0; i < SOFT_N; i++) {
            int j = (i + 1) % SOFT_N;
            double dx = x[i] - x[j], dy = y[i] - y[j];
            double len = sqrt(dx * dx + dy * dy);
            double C, dl, inv;
            if (len < 1e-12) return -1;
            C = len - rest;
            inv = 2.0 + alpha;
            dl = (-C - alpha * lambda_e[i]) / inv;
            lambda_e[i] += dl;
            dx /= len;
            dy /= len;
            x[i] += dl * dx;
            y[i] += dl * dy;
            x[j] -= dl * dx;
            y[j] -= dl * dy;
            moved2 += 2.0 * dl * dl;
        }
        {
            double A = poly_area(x, y);
            double C = A - A0;
            double g2 = 0;
            double gx[SOFT_N], gy[SOFT_N];
            for (i = 0; i < SOFT_N; i++) {
                int ip = (i + 1) % SOFT_N;
                int im = (i + SOFT_N - 1) % SOFT_N;
                gx[i] = 0.5 * (y[ip] - y[im]);
                gy[i] = 0.5 * (x[im] - x[ip]);
                g2 += gx[i] * gx[i] + gy[i] * gy[i];
            }
            if (g2 > 1e-18) {
                double dl = (-C - alpha * lambda_a) / (g2 + alpha);
                lambda_a += dl;
                for (i = 0; i < SOFT_N; i++) {
                    double dxp = dl * gx[i], dyp = dl * gy[i];
                    x[i] += dxp;
                    y[i] += dyp;
                    moved2 += dxp * dxp + dyp * dyp;
                }
            }
        }
    }
    for (i = 0; i < SOFT_N; i++) {
        if (x[i] != x[i] || y[i] != y[i]) return -1;
    }
    /* Dissipation is the squared length of the constraint corrections, not a kinetic integral. */
    if (diss) *diss = moved2;
    return 0;
}

typedef struct {
    double proprio[2];
    double contact;
    double ray[4];
} Sense;

static double bus_fuse(const Sense *obs, const Sense *pred, double *residual) {
    double rp = (obs->proprio[0] - pred->proprio[0]) + (obs->proprio[1] - pred->proprio[1]);
    double rc = obs->contact - pred->contact;
    double rr = 0;
    int i;
    for (i = 0; i < 4; i++) rr += obs->ray[i] - pred->ray[i];
    if (residual) *residual = rp * rp + rc * rc + rr * rr;
    /* precisions: proprio 1, contact 0.5, rays 0.25. A 2% mask keeps ray 0 only. */
    return (1.0 * rp + 0.5 * rc + 0.25 * (obs->ray[0] - pred->ray[0])) / (1.0 + 0.5 + 0.25);
}

int fsa_soft_measure(double *rel, double *diss_out) {
    double x[SOFT_N], y[SOFT_N], A0, A1, diss = -1, rest;
    int i;
    for (i = 0; i < SOFT_N; i++) {
        double th = 6.283185307179586 * i / SOFT_N;
        x[i] = cos(th);
        y[i] = sin(th);
    }
    rest = hypot(x[0] - x[1], y[0] - y[1]);
    A0 = poly_area(x, y);
    x[0] += 0.15;
    if (xpbd_settle(x, y, rest, A0, 1.0 / 60.0, 8, &diss) != 0) return -1;
    A1 = poly_area(x, y);
    if (rel) *rel = fabs(A1 - A0) / fabs(A0);
    if (diss_out) *diss_out = diss;
    return 0;
}

/* Squash the polygon on y, then let the area constraint restore volume.
   The x-extent should grow. A puncture (area target dropped) does not. */
int fsa_soft_squeeze(double *axial_ratio, double *punct_rel) {
    double x[SOFT_N], y[SOFT_N], A0, rest, x0, x1, diss;
    int i;
    for (i = 0; i < SOFT_N; i++) {
        double th = 6.283185307179586 * i / SOFT_N;
        x[i] = cos(th);
        y[i] = sin(th);
    }
    rest = hypot(x[0] - x[1], y[0] - y[1]);
    A0 = poly_area(x, y);
    x0 = 0;
    for (i = 0; i < SOFT_N; i++)
        if (fabs(x[i]) > x0) x0 = fabs(x[i]);
    for (i = 0; i < SOFT_N; i++) y[i] *= 0.55;
    if (xpbd_settle(x, y, rest, A0, 1.0 / 60.0, 12, &diss) != 0) return -1;
    x1 = 0;
    for (i = 0; i < SOFT_N; i++)
        if (fabs(x[i]) > x1) x1 = fabs(x[i]);
    if (axial_ratio) *axial_ratio = x0 > 0 ? x1 / x0 : 0;
    for (i = 0; i < SOFT_N; i++) {
        double th = 6.283185307179586 * i / SOFT_N;
        x[i] = cos(th);
        y[i] = sin(th);
    }
    x[0] += 0.4;
    if (xpbd_settle(x, y, rest, A0 * 0.5, 1.0 / 60.0, 8, &diss) != 0) return -1;
    if (punct_rel) *punct_rel = fabs(poly_area(x, y) - A0) / fabs(A0);
    return 0;
}

int fsa_soft_selftest(FILE *err) {
    int fails = 0, i;
    double x[SOFT_N], y[SOFT_N], A0, A1, diss = -1, rest;
#define S(c)                                                                                       \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(err ? err : stderr, "soft FAIL %s\n", #c);                                     \
            fails++;                                                                               \
        }                                                                                          \
    } while (0)
    for (i = 0; i < SOFT_N; i++) {
        double th = 6.283185307179586 * i / SOFT_N;
        x[i] = cos(th);
        y[i] = sin(th);
    }
    rest = hypot(x[0] - x[1], y[0] - y[1]);
    A0 = poly_area(x, y);
    x[0] += 0.15;
    S(xpbd_settle(x, y, rest, A0, 1.0 / 60.0, 8, &diss) == 0);
    A1 = poly_area(x, y);
    S(fabs(A1 - A0) / fabs(A0) < 0.01);
    S(diss > 0);
    {
        FsaLedger L;
        double pools[FSA_E_NPOOLS];
        int q, pi;
        for (pi = 0; pi < FSA_E_NPOOLS; pi++) pools[pi] = 0;
        pools[FSA_E_ATP] = 100;
        fsa_ledger_init(&L, pools);
        q = (int)(diss * 1000.0);
        if (q < 1) q = 1;
        S(fsa_ledger_move(&L, FSA_E_ATP, FSA_E_DISS, q) == 0);
        S(fsa_ledger_ok(&L));
        S(fsa_comp_total(L.pool[FSA_E_DISS]) + 1e-15 >= (double)q);
        S(fsa_ledger_move(&L, FSA_E_DISS, FSA_E_ATP, 1) != 0);
    }
    x[2] += 3.0;
    S(xpbd_settle(x, y, rest, A0, 1.0 / 60.0, 12, &diss) == 0);
    {
        Sense o, p;
        double r = 1, f1, f2;
        memset(&o, 0, sizeof o);
        memset(&p, 0, sizeof p);
        o.proprio[0] = 1;
        o.contact = 0.2;
        o.ray[0] = 0.5;
        p = o;
        f1 = bus_fuse(&o, &p, &r);
        S(r == 0 && f1 == 0);
        p.proprio[0] = 0;
        f2 = bus_fuse(&o, &p, &r);
        S(r > 0 && f2 != 0);
    }
    return fails;
#undef S
}

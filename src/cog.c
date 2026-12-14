#include "fsa.h"
#include <string.h>

int fsa_lif_step(FsaLif *n, int32_t current, int32_t leak_q16, int32_t thresh) {
    if (n->refr > 0) {
        n->refr--;
        n->v = 0;
        return 0;
    }
    int32_t leaked = fsa_qmul(n->v, leak_q16);
    n->v = fsa_qadd(leaked, current);
    if (n->v >= thresh) {
        n->v = 0;
        n->refr = 2;
        return 1;
    }
    return 0;
}

double fsa_cfc_step(double h, double x, double wf, double wg, double wh, double dt) {
    double f = fsa_sigmoid_det(wf * x + h);
    double g = fsa_tanh_det(wg * x);
    double hh = fsa_tanh_det(wh * h);
    double gate = fsa_sigmoid_det(-f * dt);
    double y = gate * g + (1.0 - gate) * hh;
    if (y > 1) y = 1;
    if (y < -1) y = -1;
    return y;
}

int32_t fsa_scan_step(int32_t s, int32_t a, int32_t b, int32_t x) {
    return fsa_qadd(fsa_qmul(a, s), fsa_qmul(b, x));
}

int fsa_dcaap_xor(int apical, int basal) {
    int ap = apical ? 1 : 0;
    int base = basal ? 1 : 0;
    return ap ? (1 - base) : base;
}

void fsa_hopfield_step(const double *patterns, int m, int d, const double *query, double beta,
                       double *recon) {
    if (m > 32) m = 32;
    if (d > 64) d = 64;
    double score[32];
    double maxs = -1e300;
    for (int i = 0; i < m; i++) {
        double dot = 0;
        for (int j = 0; j < d; j++) dot += patterns[i * d + j] * query[j];
        score[i] = beta * dot;
        if (score[i] > maxs) maxs = score[i];
    }
    double w[32], Z = 0;
    for (int i = 0; i < m; i++) {
        w[i] = fsa_exp_det(score[i] - maxs);
        Z += w[i];
    }
    if (Z == 0) Z = 1;
    for (int j = 0; j < d; j++) recon[j] = 0;
    for (int i = 0; i < m; i++) {
        double wi = w[i] / Z;
        for (int j = 0; j < d; j++) recon[j] += wi * patterns[i * d + j];
    }
}

void fsa_lsm_step(const int8_t *W, const int8_t *Win, int n, int n_in,
                  const int32_t *x, const int32_t *u, int32_t leak_q16, int32_t *xnext) {
    if (n > 64) n = 64;
    for (int i = 0; i < n; i++) {
        int32_t acc = 0;
        for (int j = 0; j < n; j++) {
            int32_t w = (int32_t)W[i * n + j] << 8;
            acc = fsa_qadd(acc, fsa_qmul(w, x[j]));
        }
        for (int j = 0; j < n_in; j++) {
            int32_t w = (int32_t)Win[i * n_in + j] << 12;
            acc = fsa_qadd(acc, fsa_qmul(w, u[j]));
        }
        double th = fsa_tanh_det((double)acc / 65536.0);
        int32_t thq = (int32_t)(th * 65536.0);
        int32_t keep = fsa_qmul(leak_q16, x[i]);
        int32_t mix = fsa_qmul((int32_t)((1 << 16) - leak_q16), thq);
        xnext[i] = fsa_qadd(keep, mix);
    }
}

static int solve_spd(double *A, double *b, int d) {
    /* Gaussian elimination with partial pivot. A is row-major d*d, overwritten. */
    for (int col = 0; col < d; col++) {
        int piv = col;
        double best = A[col * d + col];
        if (best < 0) best = -best;
        for (int r = col + 1; r < d; r++) {
            double v = A[r * d + col];
            if (v < 0) v = -v;
            if (v > best) { best = v; piv = r; }
        }
        if (best < 1e-18) return -1;
        if (piv != col) {
            for (int c = 0; c < d; c++) {
                double t = A[col * d + c];
                A[col * d + c] = A[piv * d + c];
                A[piv * d + c] = t;
            }
            double t = b[col];
            b[col] = b[piv];
            b[piv] = t;
        }
        double div = A[col * d + col];
        for (int c = col; c < d; c++) A[col * d + c] /= div;
        b[col] /= div;
        for (int r = 0; r < d; r++) {
            if (r == col) continue;
            double f = A[r * d + col];
            for (int c = col; c < d; c++) A[r * d + c] -= f * A[col * d + c];
            b[r] -= f * b[col];
        }
    }
    return 0;
}

void fsa_jepa_fit(const double *ctx, const double *tgt, int n, int d, int k,
                  double *mse_before, double *mse_after) {
    if (d > 8) d = 8;
    if (k > 8) k = 8;
    if (n > 128) n = 128;
    double sse0 = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < k; j++) {
            double y = tgt[i * k + j];
            sse0 += y * y;
        }
    *mse_before = sse0 / (double)(n * k);
    double B[8 * 8];
    for (int out = 0; out < k; out++) {
        double XtX[64];
        double Xty[8];
        memset(XtX, 0, sizeof(XtX));
        memset(Xty, 0, sizeof(Xty));
        for (int i = 0; i < n; i++) {
            const double *x = ctx + i * d;
            double y = tgt[i * k + out];
            for (int a = 0; a < d; a++) {
                Xty[a] += x[a] * y;
                for (int b = 0; b < d; b++) XtX[a * d + b] += x[a] * x[b];
            }
        }
        for (int a = 0; a < d; a++) XtX[a * d + a] += 1e-6;
        if (solve_spd(XtX, Xty, d) != 0) {
            for (int a = 0; a < d; a++) Xty[a] = 0;
        }
        for (int a = 0; a < d; a++) B[out * d + a] = Xty[a];
    }
    double sse = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) {
            double pred = 0;
            for (int a = 0; a < d; a++) pred += B[j * d + a] * ctx[i * d + a];
            double e = tgt[i * k + j] - pred;
            sse += e * e;
        }
    }
    *mse_after = sse / (double)(n * k);
}

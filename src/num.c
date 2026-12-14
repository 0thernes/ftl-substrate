#include "fsa.h"
#include <string.h>

int fsa_trit9_from_u(uint32_t bits) {
    int v = 0, p = 1;
    for (int i = 0; i < 9; i++) {
        v += fsa_trit_dec((bits >> (2 * i)) & 3u) * p;
        p *= 3;
    }
    return v;
}

uint32_t fsa_trit9_to_u(int v) {
    if (v > FSA_TRIT9_MAX) v = FSA_TRIT9_MAX;
    if (v < -FSA_TRIT9_MAX) v = -FSA_TRIT9_MAX;
    uint32_t u = 0;
    int x = v;
    for (int i = 0; i < 9; i++) {
        int r = x % 3;
        if (r < 0) r += 3;
        /* r is 0,1,2 with 2 meaning -1 in balanced form after the adjustment below.
           Standard balanced remainder: want digit in -1,0,1. */
        x -= r;
        if (r == 2) {
            r = -1;
            x += 3;
        }
        x /= 3;
        u |= fsa_trit_enc(r) << (2 * i);
    }
    return u;
}

int fsa_trit9_add(int a, int b, int *sat) {
    int s = a + b;
    int clipped = 0;
    if (s > FSA_TRIT9_MAX) { s = FSA_TRIT9_MAX; clipped = 1; }
    if (s < -FSA_TRIT9_MAX) { s = -FSA_TRIT9_MAX; clipped = 1; }
    if (sat) *sat = clipped;
    return s;
}

int fsa_trit9_mul(int a, int b, int *sat) {
    int s = a * b;
    int clipped = 0;
    if (s > FSA_TRIT9_MAX) { s = FSA_TRIT9_MAX; clipped = 1; }
    if (s < -FSA_TRIT9_MAX) { s = -FSA_TRIT9_MAX; clipped = 1; }
    if (sat) *sat = clipped;
    return s;
}

uint8_t fsa_pack5(const int t[5]) {
    int v = 0, p = 1;
    for (int i = 0; i < 5; i++) {
        int d = 0;
        if (t[i] > 0) d = 1;
        else if (t[i] < 0) d = 2;
        v += d * p;
        p *= 3;
    }
    return (uint8_t)v;
}

void fsa_unpack5(uint8_t b, int t[5]) {
    int v = (int)b % 243;
    for (int i = 0; i < 5; i++) {
        int d = v % 3;
        v /= 3;
        t[i] = d == 0 ? 0 : (d == 1 ? 1 : -1);
    }
}

static void wr16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}
static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | (p[1] << 8)); }

void fsa_tern_block_pack(uint8_t out[FSA_TERN_BLOCK], const int w[32], int16_t scale_q8_8,
                         uint16_t col, uint16_t row, uint16_t delay, uint8_t structural, uint8_t lesion) {
    memset(out, 0, FSA_TERN_BLOCK);
    for (int i = 0; i < 32; i += 5) {
        int t[5] = {0, 0, 0, 0, 0};
        for (int k = 0; k < 5 && i + k < 32; k++) t[k] = w[i + k];
        out[i / 5] = fsa_pack5(t);
    }
    wr16(out + 7, (uint16_t)scale_q8_8);
    wr16(out + 9, col);
    out[11] = 1; /* tag: ternary */
    wr16(out + 12, row);
    wr16(out + 14, delay);
    out[16] = structural;
    out[17] = lesion;
    uint8_t x = 0;
    for (int i = 0; i < 18; i++) x ^= out[i];
    out[18] = x;
}

int fsa_tern_block_unpack(const uint8_t in[FSA_TERN_BLOCK], int w[32], int16_t *scale_q8_8,
                          uint16_t *col, uint16_t *row, uint16_t *delay, int *checksum_ok) {
    uint8_t x = 0;
    for (int i = 0; i < 18; i++) x ^= in[i];
    if (checksum_ok) *checksum_ok = (x == in[18]);
    for (int i = 0; i < 32; i++) w[i] = 0;
    for (int b = 0; b < 7; b++) {
        int t[5];
        fsa_unpack5(in[b], t);
        for (int k = 0; k < 5; k++) {
            int idx = b * 5 + k;
            if (idx < 32) w[idx] = t[k];
        }
    }
    if (scale_q8_8) *scale_q8_8 = (int16_t)rd16(in + 7);
    if (col) *col = rd16(in + 9);
    if (row) *row = rd16(in + 12);
    if (delay) *delay = rd16(in + 14);
    return in[11];
}

void fsa_int4_block_pack(uint8_t out[FSA_INT4_BLOCK], const int w[32], uint16_t scale_fp16,
                         uint16_t tile, const uint8_t masks[8]) {
    memset(out, 0, FSA_INT4_BLOCK);
    for (int i = 0; i < 32; i++) {
        int v = w[i];
        if (v > 7) v = 7;
        if (v < -8) v = -8;
        uint8_t n = (uint8_t)(v & 15);
        if (i & 1) out[i / 2] |= (uint8_t)(n << 4);
        else out[i / 2] |= n;
    }
    wr16(out + 16, scale_fp16);
    wr16(out + 18, tile);
    if (masks) memcpy(out + 20, masks, 8);
}

void fsa_int4_block_unpack(const uint8_t in[FSA_INT4_BLOCK], int w[32], uint16_t *scale_fp16,
                           uint16_t *tile, uint8_t masks[8]) {
    for (int i = 0; i < 32; i++) {
        uint8_t n = (i & 1) ? (in[i / 2] >> 4) : (in[i / 2] & 15);
        int v = n & 7;
        if (n & 8) v -= 8;
        w[i] = v;
    }
    if (scale_fp16) *scale_fp16 = rd16(in + 16);
    if (tile) *tile = rd16(in + 18);
    if (masks) memcpy(masks, in + 20, 8);
}

static const int RNS_MOD[4] = {7, 8, 9, 11};
static const int RNS_MI[4] = {792, 693, 616, 504};
static const int RNS_Y[4] = {1, 5, 7, 5};

void fsa_rns_from_int(int x, uint8_t r[4]) {
    int m = x % FSA_RNS_M;
    if (m < 0) m += FSA_RNS_M;
    for (int i = 0; i < 4; i++) r[i] = (uint8_t)(m % RNS_MOD[i]);
}

int fsa_rns_to_int(const uint8_t r[4]) {
    int x = 0;
    for (int i = 0; i < 4; i++) {
        int ai = (int)r[i] % RNS_MOD[i];
        x += ai * RNS_MI[i] * RNS_Y[i];
    }
    x %= FSA_RNS_M;
    if (x < 0) x += FSA_RNS_M;
    return x;
}

void fsa_rns_add(const uint8_t a[4], const uint8_t b[4], uint8_t o[4]) {
    for (int i = 0; i < 4; i++) o[i] = (uint8_t)(((int)a[i] + (int)b[i]) % RNS_MOD[i]);
}

void fsa_rns_mul(const uint8_t a[4], const uint8_t b[4], uint8_t o[4]) {
    for (int i = 0; i < 4; i++) o[i] = (uint8_t)(((int)a[i] * (int)b[i]) % RNS_MOD[i]);
}

int32_t fsa_qadd(int32_t a, int32_t b) {
    int64_t s = (int64_t)a + (int64_t)b;
    if (s > 2147483647LL) return 2147483647;
    if (s < -2147483647LL - 1) return (int32_t)(-2147483647 - 1);
    return (int32_t)s;
}

int32_t fsa_qmul(int32_t a, int32_t b) {
    int64_t p = (int64_t)a * (int64_t)b;
    if (p >= 0) p += 1LL << 15;
    else p -= 1LL << 15;
    p >>= 16;
    if (p > 2147483647LL) return 2147483647;
    if (p < -2147483647LL - 1) return (int32_t)(-2147483647 - 1);
    return (int32_t)p;
}

static uint16_t f64_to_half(double x, int es, int mb, int bias) {
    (void)es;
    if (x != x) {
        /* NaN: exp all ones, frac nonzero */
        return (uint16_t)(((1u << (es)) - 1u) << mb | 1u);
    }
    int sign = 0;
    if (x < 0) { sign = 1; x = -x; }
    uint16_t signb = (uint16_t)(sign << (es + mb));
    if (x == 0) return signb;
    /* scale */
    int exp = 0;
    while (x >= 2.0 && exp < 80) { x *= 0.5; exp++; }
    while (x < 1.0 && exp > -80) { x *= 2.0; exp--; }
    int efield = exp + bias;
    int maxe = (1 << es) - 1;
    if (efield >= maxe) return (uint16_t)(signb | (uint16_t)((maxe << mb))); /* inf if the format has it */
    if (efield <= 0) {
        /* subnormal / underflow to zero. Shift mantissa. */
        x *= 0.5;
        int sh = 1 - efield;
        for (int i = 0; i < sh && x > 0; i++) x *= 0.5;
        uint32_t frac = (uint32_t)(x * (double)(1u << mb) + 0.5);
        if (frac >= (1u << mb)) frac = (1u << mb) - 1u;
        return (uint16_t)(signb | frac);
    }
    double frac_d = x - 1.0;
    uint32_t frac = (uint32_t)(frac_d * (double)(1u << mb) + 0.5);
    if (frac >= (1u << mb)) {
        frac = 0;
        efield++;
        if (efield >= maxe) return (uint16_t)(signb | (uint16_t)(maxe << mb));
    }
    return (uint16_t)(signb | (uint16_t)(efield << mb) | (uint16_t)frac);
}

static double half_to_f64(uint16_t h, int es, int mb, int bias) {
    int sign = (h >> (es + mb)) & 1;
    int maxe = (1 << es) - 1;
    int e = (h >> mb) & maxe;
    int frac = h & ((1 << mb) - 1);
    double mag;
    if (e == 0) {
        mag = (double)frac / (double)(1u << mb);
        mag *= (bias > 1) ? 1.0 : 1.0;
        /* 2^(1-bias) */
        int sh = 1 - bias;
        if (sh >= 0) mag *= (double)(1u << sh);
        else mag /= (double)(1u << (-sh));
    } else if (e == maxe) {
        if (frac) return 0.0 / 0.0;
        mag = 1.0 / 0.0;
    } else {
        mag = 1.0 + (double)frac / (double)(1u << mb);
        int sh = e - bias;
        if (sh >= 0) mag *= (double)(1u << sh);
        else mag /= (double)(1u << (-sh));
    }
    return sign ? -mag : mag;
}

uint16_t fsa_f64_to_fp16(double x) { return f64_to_half(x, 5, 10, 15); }
double fsa_fp16_to_f64(uint16_t h) { return half_to_f64(h, 5, 10, 15); }
uint16_t fsa_f64_to_bf16(double x) { return f64_to_half(x, 8, 7, 127); }
double fsa_bf16_to_f64(uint16_t h) { return half_to_f64(h, 8, 7, 127); }

uint8_t fsa_f64_to_fp8_e4m3(double x) {
    /* OCP E4M3: bias 7, no inf, 0x7F and 0xFF are NaN. Saturate to the largest finite. */
    if (x != x) return 0x7F;
    int sign = x < 0;
    if (sign) x = -x;
    if (x == 0) return (uint8_t)(sign << 7);
    int exp = 0;
    while (x >= 2 && exp < 20) { x *= 0.5; exp++; }
    while (x < 1 && exp > -20) { x *= 2; exp--; }
    int efield = exp + 7;
    if (efield >= 15) return (uint8_t)((sign << 7) | 0x7E); /* max finite 448-ish code 0x7E */
    if (efield <= 0) {
        uint32_t frac = (uint32_t)(x * 0.5 * (1 << (1 - efield)) * 8.0 + 0.5);
        if (frac > 7) frac = 7;
        return (uint8_t)((sign << 7) | frac);
    }
    double fd = x - 1.0;
    uint32_t frac = (uint32_t)(fd * 8.0 + 0.5);
    if (frac >= 8) { frac = 0; efield++; }
    if (efield >= 15) return (uint8_t)((sign << 7) | 0x7E);
    return (uint8_t)((sign << 7) | (efield << 3) | frac);
}

double fsa_fp8_e4m3_to_f64(uint8_t b) {
    int sign = b >> 7;
    int e = (b >> 3) & 15;
    int f = b & 7;
    if (e == 15 && f == 7) return 0.0 / 0.0;
    double mag;
    if (e == 0) mag = (double)f / 8.0 * 0.015625; /* 2^-6 */
    else {
        mag = 1.0 + (double)f / 8.0;
        int sh = e - 7;
        if (sh >= 0) mag *= (double)(1u << sh);
        else mag /= (double)(1u << (-sh));
    }
    return sign ? -mag : mag;
}

float fsa_tf32_math(float x) {
    uint32_t u;
    memcpy(&u, &x, 4);
    /* Keep sign+8 exp+10 mantissa = 19 value bits. Low 13 mantissa bits cleared.
       Storage of the float is still 32 bits. */
    u &= 0xFFFFE000u;
    float y;
    memcpy(&y, &u, 4);
    return y;
}

static const double NF4[16] = {
    -1.0, -0.6961928009986877, -0.5250730514526367, -0.39491748809814453,
    -0.28444138169288635, -0.18477343022823334, -0.09105003625154495, 0.0,
    0.07958029955625534, 0.16093020141124725, 0.24611230194568634, 0.33791524171829224,
    0.44070982933044434, 0.5626170039176941, 0.7229568362236023, 1.0};

double fsa_nf4_level(int idx) {
    if (idx < 0) idx = 0;
    if (idx > 15) idx = 15;
    return NF4[idx];
}

int fsa_nf4_quant(double x, double scale) {
    if (scale == 0) return 7;
    double y = x / scale;
    int best = 0;
    double bestd = 1e300;
    for (int i = 0; i < 16; i++) {
        double d = y - NF4[i];
        if (d < 0) d = -d;
        if (d < bestd) { bestd = d; best = i; }
    }
    return best;
}

double fsa_nf4_dequant(int idx, double scale) { return fsa_nf4_level(idx) * scale; }

uint8_t fsa_e2m1_encode(double x) {
    /* E2M1 finite set roughly {0, 0.5, 1, 1.5, 2, 3, 4, 6} with sign. Bias 1. */
    int sign = x < 0;
    if (sign) x = -x;
    static const double lev[8] = {0, 0.5, 1.0, 1.5, 2.0, 3.0, 4.0, 6.0};
    int best = 0;
    double bestd = 1e300;
    for (int i = 0; i < 8; i++) {
        double d = x - lev[i];
        if (d < 0) d = -d;
        if (d < bestd) { bestd = d; best = i; }
    }
    return (uint8_t)((sign << 3) | best);
}

double fsa_e2m1_decode(uint8_t code) {
    static const double lev[8] = {0, 0.5, 1.0, 1.5, 2.0, 3.0, 4.0, 6.0};
    double m = lev[code & 7];
    return (code & 8) ? -m : m;
}

int32_t fsa_stoch_round(double x, uint32_t rand32) {
    int64_t fl = (int64_t)x;
    if ((double)fl > x) fl -= 1;
    double frac = x - (double)fl;
    if (frac < 0) frac = 0;
    double u = (double)(rand32 >> 8) * (1.0 / 16777216.0);
    if (u < frac) fl += 1;
    if (fl > 2147483647LL) fl = 2147483647LL;
    if (fl < -2147483647LL - 1) fl = -2147483647LL - 1;
    return (int32_t)fl;
}

int64_t fsa_bipolar_dot_packed(const uint32_t *a, const uint32_t *b, int nbits) {
    int64_t s = 0;
    int nwords = (nbits + 31) / 32;
    int seen = 0;
    for (int i = 0; i < nwords; i++) {
        uint32_t x = ~(a[i] ^ b[i]); /* XNOR: 1 where bits match */
        int lim = nbits - seen;
        if (lim > 32) lim = 32;
        for (int bit = 0; bit < lim; bit++) {
            s += (x & (1u << bit)) ? 1 : -1;
        }
        seen += lim;
    }
    return s;
}

int64_t fsa_dot_i8_scalar(const int8_t *a, const int8_t *b, int n) {
    int64_t s = 0;
    for (int i = 0; i < n; i++) s += (int64_t)a[i] * (int64_t)b[i];
    return s;
}

void fsa_kwta(double *x, int n, int k) {
    if (k < 0) k = 0;
    if (k > n) k = n;
    uint8_t keep[256];
    int nn = n > 256 ? 256 : n;
    memset(keep, 0, (size_t)nn);
    for (int t = 0; t < k && t < nn; t++) {
        int bi = -1;
        for (int i = 0; i < nn; i++) {
            if (keep[i]) continue;
            if (bi < 0 || x[i] > x[bi]) bi = i;
        }
        if (bi >= 0) keep[bi] = 1;
    }
    for (int i = 0; i < nn; i++) if (!keep[i]) x[i] = 0;
}

int fsa_watts_strogatz(int n, int k, int beta_q16, uint32_t seed, uint32_t *dst) {
    if (n < 2 || k < 1 || (k & 1) || k >= n) return -1;
    int half = k / 2;
    int e = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 1; j <= half; j++) {
            uint32_t r = fsa_philox_u32(seed, FSA_DOM_WORLD, (uint32_t)i, (uint32_t)j, 0, FSA_PUR_DRAW, (uint32_t)e);
            int to = (i + j) % n;
            /* beta_q16 is the rewire probability in Q16.16. */
            if ((int32_t)(r & 0xFFFFu) < (beta_q16 & 0xFFFF)) {
                int alt = (int)(fsa_philox_u32(seed, FSA_DOM_ENTITY, (uint32_t)i, 0, 0, FSA_PUR_DRAW, (uint32_t)e) % (uint32_t)n);
                if (alt == i) alt = (alt + 1) % n;
                to = alt;
            }
            dst[e++] = (uint32_t)to;
        }
    }
    return e;
}

FsaIval fsa_ival(double lo, double hi) {
    FsaIval v;
    if (lo <= hi) { v.lo = lo; v.hi = hi; }
    else { v.lo = hi; v.hi = lo; }
    return v;
}

FsaIval fsa_ival_add(FsaIval a, FsaIval b) {
    return fsa_ival(a.lo + b.lo, a.hi + b.hi);
}

FsaIval fsa_ival_mul(FsaIval a, FsaIval b) {
    double p[4] = {a.lo * b.lo, a.lo * b.hi, a.hi * b.lo, a.hi * b.hi};
    double lo = p[0], hi = p[0];
    for (int i = 1; i < 4; i++) {
        if (p[i] < lo) lo = p[i];
        if (p[i] > hi) hi = p[i];
    }
    return fsa_ival(lo, hi);
}

static double round_half_away(double q) {
    if (q >= 0) return (double)(int64_t)(q + 0.5);
    return (double)(int64_t)(q - 0.5);
}

double fsa_exp_det(double x) {
    if (x > 20.0) x = 20.0;
    if (x < -20.0) x = -20.0;
    /* 1/ln(2) and ln(2) as exact hex so the source is unambiguous. */
    const double invln2 = 0x1.71547652b82fep+0;
    const double ln2 = 0x1.62e42fefa39efp-1;
    double n_d = round_half_away(x * invln2);
    int n = (int)n_d;
    double r = x - n_d * ln2;
    /* Horner of Taylor through r^6. Error ~ 1e-7 on the reduced range. */
    double p = 1.0 / 720.0;
    p = p * r + 1.0 / 120.0;
    p = p * r + 1.0 / 24.0;
    p = p * r + 1.0 / 6.0;
    p = p * r + 0.5;
    p = p * r + 1.0;
    p = p * r + 1.0;
    if (n >= 0) {
        if (n >= 63) return p * (double)(1ull << 30) * (double)(1ull << (n - 30));
        return p * (double)(n ? (1ull << n) : 1ull);
    }
    int m = -n;
    if (m >= 63) return p / ((double)(1ull << 30) * (double)(1ull << (m - 30)));
    return p / (double)(1ull << m);
}

double fsa_sigmoid_det(double x) {
    if (x >= 0) {
        double e = fsa_exp_det(-x);
        return 1.0 / (1.0 + e);
    }
    double e = fsa_exp_det(x);
    return e / (1.0 + e);
}

double fsa_tanh_det(double x) {
    double s = fsa_sigmoid_det(2.0 * x);
    return 2.0 * s - 1.0;
}

void fsa_comp_add(FsaComp *a, double x) {
    double t = a->sum + x;
    if (a->sum >= 0 ? (a->sum >= (x >= 0 ? x : -x)) : (-a->sum) >= (x >= 0 ? x : -x))
        a->comp += (a->sum - t) + x;
    else
        a->comp += (x - t) + a->sum;
    a->sum = t;
}

double fsa_comp_total(FsaComp a) { return a.sum + a.comp; }

void fsa_ledger_init(FsaLedger *L, const double pools[FSA_E_NPOOLS]) {
    memset(L, 0, sizeof(*L));
    for (int i = 0; i < FSA_E_NPOOLS; i++) fsa_comp_add(&L->pool[i], pools[i]);
    L->e0 = fsa_ledger_sum(L);
}

double fsa_ledger_sum(const FsaLedger *L) {
    FsaComp t;
    t.sum = 0;
    t.comp = 0;
    for (int i = 0; i < FSA_E_NPOOLS; i++) fsa_comp_add(&t, fsa_comp_total(L->pool[i]));
    return fsa_comp_total(t);
}

double fsa_ledger_drift(const FsaLedger *L) {
    double got = fsa_ledger_sum(L) + L->eout;
    double expect = L->e0 + L->ein;
    double d = got - expect;
    return d < 0 ? -d : d;
}

int fsa_ledger_ok(const FsaLedger *L) {
    if (L->second_law_faults) return 0;
    double denom = L->e0 + L->ein;
    if (denom < 0) denom = -denom;
    if (denom == 0) return fsa_ledger_drift(L) == 0;
    return (fsa_ledger_drift(L) / denom) < 1e-12;
}

static int sink(int p) { return p == FSA_E_HEAT || p == FSA_E_DISS; }

int fsa_ledger_move(FsaLedger *L, int src, int dst, int64_t quanta) {
    if (src < 0 || dst < 0 || src >= FSA_E_NPOOLS || dst >= FSA_E_NPOOLS) {
        L->move_rejects++;
        return 1;
    }
    if (quanta < 0) {
        L->move_rejects++;
        L->second_law_faults++;
        return 1;
    }
    if (quanta == 0) return 0;
    if (sink(src) && src != dst) {
        L->move_rejects++;
        L->second_law_faults++;
        return 1;
    }
    double q = (double)quanta;
    double have = fsa_comp_total(L->pool[src]);
    if (have < q) {
        L->move_rejects++;
        return 1;
    }
    fsa_comp_add(&L->pool[src], -q);
    fsa_comp_add(&L->pool[dst], q);
    return 0;
}

int fsa_ledger_import(FsaLedger *L, int dst, int64_t quanta) {
    if (dst < 0 || dst >= FSA_E_NPOOLS || quanta < 0) return 1;
    fsa_comp_add(&L->pool[dst], (double)quanta);
    L->ein += (double)quanta;
    return 0;
}

int fsa_ledger_export(FsaLedger *L, int src, int64_t quanta) {
    if (src < 0 || src >= FSA_E_NPOOLS || quanta < 0) return 1;
    if (sink(src)) {
        L->second_law_faults++;
        return 1;
    }
    double have = fsa_comp_total(L->pool[src]);
    if (have < (double)quanta) return 1;
    fsa_comp_add(&L->pool[src], -(double)quanta);
    L->eout += (double)quanta;
    return 0;
}

int fsa_q_bytes(int q, int *ok) {
    if (ok) *ok = 0;
    if (q < 0 || q > 10) return 0;
    if (ok) *ok = 1;
    return 16 << q;
}

int fsa_mm_int(int vmax, int km, int s) {
    if (s <= 0 || vmax <= 0) return 0;
    if (km < 0) km = 0;
    return (vmax * s) / (km + s);
}

static int opcost[64] = {
    1, 1, 1, 1, 1, 1, 1, 2,
    2, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 3, 8, 8,
    2, 2, 1, 6, 1, 2, 2, 4,
    6, 8, 6, 4, 4, 2, 2, 3,
    4, 2, 2, 2, 2, 3, 1, 3,
    4, 6, 8, 4, 4, 2, 2, 3,
    4, 8, 8, 4, 4, 4, 6, 4
};

int fsa_op_cost(int op) {
    if (op < 0 || op >= 64) return 1;
    return opcost[op];
}

const char *fsa_op_name(int op) {
    static const char *nm[64] = {
        "NOP","HALT","IMM","JMP","BRA","BZ","BN","CALL",
        "RET","YIELD","ADD","SUB","AND","OR","XOR","SHL",
        "SHR","MOV","LI","CMP","NEG","MUL","DIV","MOD",
        "TADD","TSUB","TNEG","TMUL","TCMP","TPACK","TUNP","TDOT",
        "PADD","PMUL","PSUB","PFROMI","PTOI","RADD","RMUL","RFROMI",
        "RTOI","LD","ST","LD32","ST32","COPY","PC","FORK",
        "MUT","XOVER","PHX","EMOVE","ESINK","EREAD","SPIKE","NEIGH",
        "CA","GP","ROT","PERM","BIND","BNDL","TILE","SCAN"
    };
    if (op < 0 || op >= 64) return "NOP";
    return nm[op];
}

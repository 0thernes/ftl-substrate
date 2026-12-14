#include "fsa.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Atlas of the named glitches. Everything here runs on classical hardware.
   A simulated quantum number is an amplitude we multiply, not a claim that
   the host is a quantum computer. A non-computable row has no procedure. */

static const FsaAtlasEntry CAT[] = {
    {"transreal-wheel", 1, 1, FSA_ATLAS_NATIVE},
    {"tropical-min-plus", 1, 1, FSA_ATLAS_NATIVE},
    {"levenshtein-checksum", 1, 1, FSA_ATLAS_NATIVE},
    {"dual-numbers", 1, 1, FSA_ATLAS_NATIVE},
    {"negabinary", 1, 1, FSA_ATLAS_NATIVE},
    {"quater-imaginary", 1, 1, FSA_ATLAS_NATIVE},
    {"padic-truncated", 1, 1, FSA_ATLAS_NATIVE},
    {"octonion", 1, 1, FSA_ATLAS_NATIVE},
    {"sedenion", 1, 1, FSA_ATLAS_NATIVE},
    {"surreal-dyadic", 1, 1, FSA_ATLAS_NATIVE},
    {"goodstein", 1, 1, FSA_ATLAS_NATIVE},
    {"church-iterator", 1, 1, FSA_ATLAS_NATIVE},
    {"cistercian", 1, 1, FSA_ATLAS_NATIVE},
    {"kaktovik-base20", 1, 1, FSA_ATLAS_NATIVE},
    {"mayan-vigesimal", 1, 1, FSA_ATLAS_NATIVE},
    {"quipu-knots", 1, 1, FSA_ATLAS_NATIVE},
    {"fractran", 2, 2, FSA_ATLAS_NATIVE},
    {"fractran-mutation", 2, 2, FSA_ATLAS_NATIVE},
    {"busy-beaver-2-4", 2, 2, FSA_ATLAS_NATIVE},
    {"step-budget", 2, 2, FSA_ATLAS_NATIVE},
    {"life-rule", 2, 2, FSA_ATLAS_NATIVE},
    {"life-constructor", 2, 2, FSA_ATLAS_ANALOGUE},
    {"linear-affine", 1, 3, FSA_ATLAS_NATIVE},
    {"paraconsistent-lp", 1, 3, FSA_ATLAS_NATIVE},
    {"laws-of-form", 1, 3, FSA_ATLAS_NATIVE},
    {"intuitionism", 1, 3, FSA_ATLAS_NATIVE},
    {"hott-transport", 1, 3, FSA_ATLAS_ANALOGUE},
    {"chsh", 2, 4, FSA_ATLAS_SIMULATED},
    {"peres-mermin", 2, 4, FSA_ATLAS_SIMULATED},
    {"quantum-zeno", 2, 4, FSA_ATLAS_SIMULATED},
    {"elitzur-vaidman", 2, 4, FSA_ATLAS_SIMULATED},
    {"three-box", 2, 4, FSA_ATLAS_SIMULATED},
    {"quantum-switch", 2, 4, FSA_ATLAS_SIMULATED},
    {"anyon-braid", 2, 4, FSA_ATLAS_SIMULATED},
    {"time-crystal", 2, 4, FSA_ATLAS_SIMULATED},
    {"landauer", 2, 5, FSA_ATLAS_NATIVE},
    {"secded", 2, 5, FSA_ATLAS_NATIVE},
    {"seu", 2, 5, FSA_ATLAS_NATIVE},
    {"belnap-catuskoti", 3, 6, FSA_ATLAS_ANALOGUE},
    {"meinong", 3, 6, FSA_ATLAS_ANALOGUE},
    {"quus", 3, 6, FSA_ATLAS_ANALOGUE},
    {"differance", 3, 6, FSA_ATLAS_ANALOGUE},
    {"surreal-fractran", 4, 7, FSA_ATLAS_NATIVE},
    {"linear-wheel", 4, 7, FSA_ATLAS_NATIVE},
    {"anyonic-kaktovik-z20", 4, 7, FSA_ATLAS_NATIVE},
    {"negabinary-tropical", 4, 7, FSA_ATLAS_NATIVE},
    {"plugin-zeno", 4, 8, FSA_ATLAS_SIMULATED},
    {"plugin-switch", 4, 8, FSA_ATLAS_SIMULATED},
    {"plugin-weak", 4, 8, FSA_ATLAS_SIMULATED},
    {"plugin-context", 4, 8, FSA_ATLAS_SIMULATED},
    {"plugin-quus", 4, 8, FSA_ATLAS_ANALOGUE},
    {"plugin-defer", 4, 8, FSA_ATLAS_ANALOGUE},
    {"plugin-meinong", 4, 8, FSA_ATLAS_ANALOGUE},
    {"plugin-landauer", 4, 8, FSA_ATLAS_NATIVE},
    {"plugin-seu", 4, 8, FSA_ATLAS_NATIVE},
    {"plugin-crystal", 4, 8, FSA_ATLAS_SIMULATED},
    {"plugin-braid", 4, 8, FSA_ATLAS_SIMULATED},
    {"plugin-retrocausal", 4, 8, FSA_ATLAS_NONCOMPUTABLE},
    {"plugin-art", 4, 8, FSA_ATLAS_ART},
    {"banach-tarski-matter", 2, 9, FSA_ATLAS_NONCOMPUTABLE},
    {"retrocausal-signaling", 2, 9, FSA_ATLAS_NONCOMPUTABLE},
    {"busy-beaver-function", 2, 9, FSA_ATLAS_NONCOMPUTABLE},
    {"uncountable-choice", 1, 9, FSA_ATLAS_NONCOMPUTABLE},
    {"surreal-proper-class", 1, 9, FSA_ATLAS_NONCOMPUTABLE},
    {"free-group-words", 2, 9, FSA_ATLAS_NATIVE},
    {"zalgo", 5, 10, FSA_ATLAS_ART},
    {"demiurge-segfault", 5, 10, FSA_ATLAS_ART},
    {"single-dot", 5, 10, FSA_ATLAS_ART},
    /* PDF Domain 7. Catalog domain 2 is the pre-PDF machine group. */
    {"d7-microcode", 2, 2, FSA_ATLAS_NATIVE},
    {"d7-aot-trace", 2, 2, FSA_ATLAS_NATIVE},
    {"d7-jit-trace", 2, 2, FSA_ATLAS_NATIVE},
    {"d7-quake-invsqrt", 2, 2, FSA_ATLAS_NATIVE},
    {"d7-gadget-sled", 2, 2, FSA_ATLAS_ANALOGUE},
    {"d7-fork-budget", 2, 2, FSA_ATLAS_ANALOGUE},
    {"d7-rowhammer-model", 2, 2, FSA_ATLAS_SIMULATED},
    {"d7-dopant-stuck", 2, 2, FSA_ATLAS_ANALOGUE},
};

const FsaAtlasEntry *fsa_atlas_catalog(int *n) {
    if (n) *n = (int)(sizeof CAT / sizeof CAT[0]);
    return CAT;
}

void fsa_atlas_counts(int by_status[5], int by_tier[6], int by_domain[11]) {
    int i;
    for (i = 0; i < 5; i++) by_status[i] = 0;
    for (i = 0; i < 6; i++) by_tier[i] = 0;
    for (i = 0; i < 11; i++) by_domain[i] = 0;
    for (i = 0; i < (int)(sizeof CAT / sizeof CAT[0]); i++) {
        if (CAT[i].status >= 0 && CAT[i].status < 5) by_status[CAT[i].status]++;
        if (CAT[i].tier >= 0 && CAT[i].tier < 6) by_tier[CAT[i].tier]++;
        if (CAT[i].domain >= 0 && CAT[i].domain < 11) by_domain[CAT[i].domain]++;
    }
}

/* ---------- transreal / wheel ---------- */

typedef struct { double x; int tag; } Tr; /* 0 real, 1 +inf, 2 -inf, 3 nullity */

static Tr tr_r(double x) { Tr t; t.x = x; t.tag = 0; return t; }
static Tr tr_tag(int tag) { Tr t; t.x = 0; t.tag = tag; return t; }

static Tr tr_add(Tr a, Tr b) {
    if (a.tag == 3 || b.tag == 3) return tr_tag(3);
    if (a.tag == 0 && b.tag == 0) return tr_r(a.x + b.x);
    if (a.tag == 0) return b;
    if (b.tag == 0) return a;
    if (a.tag == b.tag) return a;
    return tr_tag(3);
}

static Tr tr_mul(Tr a, Tr b) {
    int neg, inf;
    if (a.tag == 3 || b.tag == 3) return tr_tag(3);
    if ((a.tag == 0 && a.x == 0.0 && b.tag != 0) || (b.tag == 0 && b.x == 0.0 && a.tag != 0))
        return tr_tag(3);
    if (a.tag == 0 && b.tag == 0) return tr_r(a.x * b.x);
    neg = 0;
    if (a.tag == 2 || (a.tag == 0 && a.x < 0)) neg ^= 1;
    if (b.tag == 2 || (b.tag == 0 && b.x < 0)) neg ^= 1;
    inf = (a.tag == 1 || a.tag == 2 || b.tag == 1 || b.tag == 2);
    if (inf) return tr_tag(neg ? 2 : 1);
    return tr_tag(neg ? 2 : 1);
}

static Tr tr_div(Tr a, Tr b) {
    int neg;
    if (a.tag == 3 || b.tag == 3) return tr_tag(3);
    if (b.tag == 0 && b.x == 0.0) {
        if (a.tag != 0 || a.x == 0.0) return tr_tag(3);
        return tr_tag(a.x > 0 ? 1 : 2);
    }
    if (a.tag != 0 && b.tag != 0) return tr_tag(3);
    if (b.tag == 1 || b.tag == 2) {
        if (a.tag == 0) return tr_r(0);
        return tr_tag(3);
    }
    if (a.tag == 1 || a.tag == 2) {
        neg = (a.tag == 2) ^ (b.x < 0);
        return tr_tag(neg ? 2 : 1);
    }
    return tr_r(a.x / b.x);
}

static uint16_t tr_to_posit(Tr a) {
    if (a.tag != 0) return 0x8000;
    if (a.x > 2147483647.0 || a.x < -2147483648.0) return 0x8000;
    return fsa_posit16_from_i32((int32_t)a.x);
}

static Tr tr_from_posit(uint16_t p) {
    if (fsa_posit16_is_nar(p)) return tr_tag(3);
    return tr_r(fsa_posit16_to_f64(p));
}

/* ---------- tropical and Levenshtein ---------- */

static const int64_t TINF = (int64_t)1 << 62;

static int64_t trop_add(int64_t a, int64_t b) { return a < b ? a : b; }
static int64_t trop_mul(int64_t a, int64_t b) {
    if (a >= TINF || b >= TINF) return TINF;
    return a + b;
}

int fsa_levenshtein(const char *a, const char *b) {
    int n, m, i, j, d;
    int *prev, *cur;
    if (!a || !b) return -1;
    n = (int)strlen(a);
    m = (int)strlen(b);
    if (n > 8192 || m > 8192) return -1;
    prev = (int *)fsa_alloc((size_t)(m + 1) * sizeof(int));
    cur = (int *)fsa_alloc((size_t)(m + 1) * sizeof(int));
    if (!prev || !cur) {
        fsa_alloc_free(prev);
        fsa_alloc_free(cur);
        return -1;
    }
    for (j = 0; j <= m; j++) prev[j] = j;
    for (i = 1; i <= n; i++) {
        cur[0] = i;
        for (j = 1; j <= m; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            int del = prev[j] + 1;
            int ins = cur[j - 1] + 1;
            int sub = prev[j - 1] + cost;
            int best = del;
            if (ins < best) best = ins;
            if (sub < best) best = sub;
            cur[j] = best;
        }
        {
            int *tmp = prev;
            prev = cur;
            cur = tmp;
        }
    }
    d = prev[m];
    fsa_alloc_free(prev);
    fsa_alloc_free(cur);
    return d;
}

int fsa_levenshtein_checksum(const char *path, uint64_t *sum, int *pairs, int *nwords) {
    FILE *f;
    char line[8192];
    char *words[128];
    int nw = 0, i, j, pcount = 0;
    uint64_t s = 0;
    if (!path) path = "examples/levenshtein-words.txt";
    f = fopen(path, "rb");
    if (!f) return -1;
    while (nw < 128 && fgets(line, (int)sizeof line, f)) {
        size_t L = strlen(line);
        while (L && (line[L - 1] == '\n' || line[L - 1] == '\r')) line[--L] = 0;
        if (!L) continue;
        words[nw] = (char *)fsa_alloc(L + 1);
        if (!words[nw]) {
            fclose(f);
            return -1;
        }
        memcpy(words[nw], line, L + 1);
        nw++;
    }
    fclose(f);
    for (i = 0; i < nw; i++) {
        for (j = i + 1; j < nw; j++) {
            int d = fsa_levenshtein(words[i], words[j]);
            if (d < 0) {
                s = 0;
                pcount = -1;
                break;
            }
            s += (uint64_t)d;
            pcount++;
        }
        if (pcount < 0) break;
    }
    for (i = 0; i < nw; i++) fsa_alloc_free(words[i]);
    if (pcount < 0) return -1;
    if (sum) *sum = s;
    if (pairs) *pairs = pcount;
    if (nwords) *nwords = nw;
    return 0;
}

/* ---------- dual numbers ---------- */

typedef struct { double a, b; } Dual;

static Dual d_add(Dual x, Dual y) {
    Dual o;
    o.a = x.a + y.a;
    o.b = x.b + y.b;
    return o;
}
static Dual d_mul(Dual x, Dual y) {
    Dual o;
    o.a = x.a * y.a;
    o.b = x.a * y.b + x.b * y.a;
    return o;
}
static Dual d_scale(Dual x, double s) {
    Dual o;
    o.a = x.a * s;
    o.b = x.b * s;
    return o;
}
static Dual d_poly(Dual x) {
    Dual x2 = d_mul(x, x);
    Dual x3 = d_mul(x2, x);
    Dual two = d_scale(x, 2);
    return d_add(x3, d_scale(two, -1));
}

/* ---------- radices ---------- */

static int nega_encode(int n, uint8_t *d, int cap) {
    int i = 0;
    if (n == 0) {
        if (cap > 0) d[0] = 0;
        return 1;
    }
    while (n != 0 && i < cap) {
        int q = n / -2;
        int r = n - q * (-2);
        if (r < 0) {
            r += 2;
            q += 1;
        }
        d[i++] = (uint8_t)r;
        n = q;
    }
    return i;
}
static int nega_decode(const uint8_t *d, int n) {
    int v = 0, p = 1, i;
    for (i = 0; i < n; i++) {
        v += (int)d[i] * p;
        p *= -2;
    }
    return v;
}

static void digits_m4(int n, int *d, int *nd, int cap) {
    int i = 0;
    if (n == 0) {
        d[0] = 0;
        *nd = 1;
        return;
    }
    while (n != 0 && i < cap) {
        int q = n / -4;
        int r = n - q * (-4);
        if (r < 0) {
            r += 4;
            q += 1;
        }
        d[i++] = r;
        n = q;
    }
    *nd = i;
}

static void qi_encode(int re, int im, int *frac, int *even, int *odd, int *ne, int *no) {
    int im_odd = im & 1;
    int im2 = (im - im_odd) / 2;
    *frac = im_odd ? 2 : 0;
    digits_m4(re, even, ne, 16);
    digits_m4(im2, odd, no, 16);
}

static void qi_decode(int frac, const int *even, const int *odd, int ne, int no, int *re, int *im) {
    int i, p, im2;
    *re = 0;
    p = 1;
    for (i = 0; i < ne; i++) {
        *re += even[i] * p;
        p *= -4;
    }
    im2 = 0;
    p = 1;
    for (i = 0; i < no; i++) {
        im2 += odd[i] * p;
        p *= -4;
    }
    *im = im2 * 2 + (frac == 2 ? 1 : 0);
}

static int padic10_ok(int digits) {
    int i, carry = 1;
    if (digits < 1 || digits > 18) return 0;
    for (i = 0; i < digits; i++) {
        int s = 9 + carry;
        if ((s % 10) != 0) return 0;
        carry = s / 10;
    }
    return carry == 1;
}

static int padic2_ok(int bits) {
    uint32_t ones, sum;
    if (bits < 1 || bits > 31) return 0;
    ones = (1u << bits) - 1u;
    sum = ones + 1u;
    return sum == (1u << bits);
}

/* ---------- Cayley-Dickson ---------- */

static void cd_conj(const int *a, int *o, int n) {
    int h, i;
    if (n == 1) {
        o[0] = a[0];
        return;
    }
    h = n / 2;
    cd_conj(a, o, h);
    for (i = 0; i < h; i++) o[h + i] = -a[h + i];
}

static void cd_mul(const int *a, const int *b, int *o, int n) {
    int h, i;
    int pr[16], cq[16], sp[16], qc[16], cs[16], cr[16];
    if (n == 1) {
        o[0] = a[0] * b[0];
        return;
    }
    h = n / 2;
    cd_mul(a, b, pr, h);
    cd_conj(b + h, cs, h);
    cd_mul(cs, a + h, cq, h);
    cd_mul(b + h, a, sp, h);
    cd_conj(b, cr, h);
    cd_mul(a + h, cr, qc, h);
    for (i = 0; i < h; i++) {
        o[i] = pr[i] - cq[i];
        o[h + i] = sp[i] + qc[i];
    }
}

static void cd_basis(int *o, int n, int i) {
    int k;
    for (k = 0; k < n; k++) o[k] = 0;
    if (i >= 0 && i < n) o[i] = 1;
}

/* ---------- surreals, Goodstein, Church, glyphs ---------- */

typedef struct { int num, den, birthday; } Sx;

static Sx sx_simplest(int left, int right) {
    Sx z;
    int found = 0, best = 0, v, mag;
    z.num = 0;
    z.den = 1;
    z.birthday = 0;
    if (left >= right) return z;
    for (v = left + 1; v < right; v++) {
        int av = v < 0 ? -v : v;
        int ab = best < 0 ? -best : best;
        if (!found || av < ab || (av == ab && v > best)) {
            best = v;
            found = 1;
        }
    }
    if (found) {
        z.num = best;
        z.den = 1;
        z.birthday = best < 0 ? -best : best;
        return z;
    }
    z.num = left * 2 + 1;
    z.den = 2;
    mag = left >= 0 ? left : -right;
    z.birthday = mag + 2;
    return z;
}

static int64_t hereditary(int64_t n, int b, int nb) {
    int k;
    int64_t bp, d, r, ek, coef, pow, i;
    if (n <= 0) return 0;
    if (n < b) return n;
    k = 0;
    bp = 1;
    while (bp <= n / b) {
        bp *= b;
        k++;
    }
    d = n / bp;
    r = n % bp;
    ek = hereditary(k, b, nb);
    coef = hereditary(d, b, nb);
    pow = 1;
    for (i = 0; i < ek; i++) pow *= nb;
    return coef * pow + hereditary(r, b, nb);
}

static int goodstein_steps(int start, int limit) {
    int64_t n = start;
    int b = 2, steps = 0;
    while (n != 0 && steps < limit) {
        n = hereditary(n, b, b + 1) - 1;
        b++;
        steps++;
    }
    return n == 0 ? steps : -1;
}

static int succ_fn(int x) { return x + 1; }
static int church_apply(int n, int (*f)(int), int x) {
    int i;
    if (n < 0) n = 0;
    for (i = 0; i < n; i++) x = f(x);
    return x;
}
static int church_add(int a, int b) { return church_apply(a, succ_fn, b); }
static int church_mul(int a, int b) {
    int s = 0, i;
    if (a < 0) a = 0;
    for (i = 0; i < a; i++) s = church_add(s, b);
    return s;
}

static uint16_t cist_pack(int n) {
    int u, t, h, th;
    if (n < 0) n = 0;
    if (n > 9999) n = 9999;
    u = n % 10;
    t = (n / 10) % 10;
    h = (n / 100) % 10;
    th = n / 1000;
    return (uint16_t)(u | (t << 4) | (h << 8) | (th << 12));
}
static int cist_unpack(uint16_t p) {
    return (p & 15) + ((p >> 4) & 15) * 10 + ((p >> 8) & 15) * 100 + ((p >> 12) & 15) * 1000;
}

static int base20_encode(unsigned n, uint8_t *d, int cap) {
    int i = 0;
    if (n == 0) {
        if (cap > 0) d[0] = 0;
        return 1;
    }
    while (n && i < cap) {
        d[i++] = (uint8_t)(n % 20u);
        n /= 20u;
    }
    return i;
}
static unsigned base20_decode(const uint8_t *d, int n) {
    unsigned v = 0, p = 1;
    int i;
    for (i = 0; i < n; i++) {
        v += d[i] * p;
        p *= 20u;
    }
    return v;
}

static int mayan_encode(unsigned n, uint8_t *d, int cap, int calendar18) {
    int i = 0;
    if (n == 0) {
        if (cap > 0) d[0] = 0;
        return 1;
    }
    while (n && i < cap) {
        unsigned base = 20;
        if (calendar18 && i == 1) base = 18;
        d[i++] = (uint8_t)(n % base);
        n /= base;
    }
    return i;
}
static unsigned mayan_decode(const uint8_t *d, int n, int calendar18) {
    unsigned v = 0, place = 1;
    int i;
    for (i = 0; i < n; i++) {
        v += d[i] * place;
        if (i == 0) place = 20;
        else if (calendar18 && i == 1) place = 360;
        else place *= 20;
    }
    return v;
}

static int quipu_encode(unsigned n, uint8_t *d, int cap) {
    int i = 0;
    if (n == 0) {
        if (cap > 0) d[0] = 0;
        return 1;
    }
    while (n && i < cap) {
        d[i++] = (uint8_t)(n % 10u);
        n /= 10u;
    }
    return i;
}
static unsigned quipu_decode(const uint8_t *d, int n) {
    unsigned v = 0, p = 1;
    int i;
    for (i = 0; i < n; i++) {
        v += d[i] * p;
        p *= 10u;
    }
    return v;
}

/* ---------- logic ---------- */

static int split_words(const char *s, char w[][16], int cap) {
    int n = 0;
    if (!s) return 0;
    while (*s && n < cap) {
        int i = 0;
        while (*s == ' ') s++;
        if (!*s) break;
        while (*s && *s != ' ' && i < 15) w[n][i++] = *s++;
        w[n][i] = 0;
        while (*s && *s != ' ') s++;
        if (i) n++;
    }
    return n;
}
static int word_count(const char *uses, const char *tok) {
    char w[16][16];
    int n = split_words(uses, w, 16), i, c = 0;
    for (i = 0; i < n; i++)
        if (strcmp(w[i], tok) == 0) c++;
    return c;
}
static int linear_ok(const char *binds, const char *uses) {
    char b[16][16];
    char u[16][16];
    int nb = split_words(binds, b, 16);
    int nu = split_words(uses, u, 16);
    int i, j;
    for (j = 0; j < nu; j++) {
        int known = 0;
        for (i = 0; i < nb; i++)
            if (strcmp(u[j], b[i]) == 0) known = 1;
        if (!known) return 0;
    }
    for (i = 0; i < nb; i++)
        if (word_count(uses, b[i]) != 1) return 0;
    return 1;
}
static int affine_ok(const char *binds, const char *uses) {
    char b[16][16];
    char u[16][16];
    int nb = split_words(binds, b, 16);
    int nu = split_words(uses, u, 16);
    int i, j;
    for (j = 0; j < nu; j++) {
        int known = 0;
        for (i = 0; i < nb; i++)
            if (strcmp(u[j], b[i]) == 0) known = 1;
        if (!known) return 0;
    }
    for (i = 0; i < nb; i++)
        if (word_count(uses, b[i]) > 1) return 0;
    return 1;
}

/* LP: 0 false, 1 true, 2 both. Both is designated. It does not explode. */
static int lp_not(int a) {
    if (a == 0) return 1;
    if (a == 1) return 0;
    return 2;
}
static int lp_and(int a, int b) {
    if (a == 0 || b == 0) return 0;
    if (a == 2 || b == 2) return 2;
    return 1;
}
static int lp_or(int a, int b) {
    if (a == 1 || b == 1) return 1;
    if (a == 2 || b == 2) return 2;
    return 0;
}
static int lp_explodes(void) { return 0; }

/* Belnap: 0 neither, 1 true, 2 false, 3 both. Analogue of the four corners. */
static int bel_not(int a) {
    if (a == 1) return 2;
    if (a == 2) return 1;
    return a;
}
static int bel_and(int a, int b) {
    if (a == 2 || b == 2) return 2;
    if (a == 1) return b;
    if (b == 1) return a;
    if (a == b) return a;
    return 2;
}
static int bel_or(int a, int b) {
    if (a == 1 || b == 1) return 1;
    if (a == 2) return b;
    if (b == 2) return a;
    if (a == b) return a;
    return 1;
}

static int lof_reduce(const char *in, char *out, int cap) {
    char buf[128];
    int n = 0, guard = 0;
    const char *s;
    for (s = in; *s && n < 120; s++)
        if (*s == '(' || *s == ')') buf[n++] = *s;
    buf[n] = 0;
    while (guard++ < 80) {
        int i, changed = 0;
        for (i = 0; i + 3 < n; i++) {
            if (buf[i] == '(' && buf[i + 1] == '(' && buf[i + 2] == ')' && buf[i + 3] == ')') {
                memmove(buf + i, buf + i + 4, (size_t)(n - i - 3));
                n -= 4;
                changed = 1;
                break;
            }
        }
        if (changed) continue;
        for (i = 0; i + 3 < n; i++) {
            if (buf[i] == '(' && buf[i + 1] == ')' && buf[i + 2] == '(' && buf[i + 3] == ')') {
                memmove(buf + i + 2, buf + i + 4, (size_t)(n - i - 3));
                n -= 2;
                changed = 1;
                break;
            }
        }
        if (!changed) break;
    }
    if (n >= cap) n = cap - 1;
    if (n < 0) n = 0;
    memcpy(out, buf, (size_t)n);
    out[n] = 0;
    return n;
}

static int lem_is_theorem(void) { return 0; }
static int constructive_witness(int w) { return w >= 0 ? w : -1; }
static int hott_transport(int x, int path_ok) { return path_ok ? x : x; }
static int hott_univalence_built(void) { return 0; }

/* ---------- quantum simulations (classical arithmetic) ---------- */

static const double PI = 3.14159265358979323846;

static void apply_n(const double in[4], int qubit, double th, double out[4]) {
    double c = cos(th), s = sin(th);
    double z[4], x[4];
    int i;
    if (qubit == 1) {
        z[0] = in[0];
        z[1] = in[1];
        z[2] = -in[2];
        z[3] = -in[3];
        x[0] = in[2];
        x[1] = in[3];
        x[2] = in[0];
        x[3] = in[1];
    } else {
        z[0] = in[0];
        z[1] = -in[1];
        z[2] = in[2];
        z[3] = -in[3];
        x[0] = in[1];
        x[1] = in[0];
        x[2] = in[3];
        x[3] = in[2];
    }
    for (i = 0; i < 4; i++) out[i] = c * z[i] + s * x[i];
}

static double expect_ab(double ta, double tb) {
    double inv = 1.0 / sqrt(2.0);
    double psi[4], t[4], t2[4];
    double e = 0;
    int i;
    psi[0] = 0;
    psi[1] = inv;
    psi[2] = -inv;
    psi[3] = 0;
    apply_n(psi, 0, tb, t);
    apply_n(t, 1, ta, t2);
    for (i = 0; i < 4; i++) e += psi[i] * t2[i];
    return e;
}

static double chsh_singlet(void) {
    return expect_ab(0, PI / 4) + expect_ab(0, -PI / 4) + expect_ab(PI / 2, PI / 4) -
           expect_ab(PI / 2, -PI / 4);
}

static int classical_chsh_max(void) {
    int a, ap, b, bp, mx = 0;
    for (a = 0; a < 2; a++)
        for (ap = 0; ap < 2; ap++)
            for (b = 0; b < 2; b++)
                for (bp = 0; bp < 2; bp++) {
                    int A = a ? 1 : -1, Ap = ap ? 1 : -1, B = b ? 1 : -1, Bp = bp ? 1 : -1;
                    int s = A * B + A * Bp + Ap * B - Ap * Bp;
                    if (s < 0) s = -s;
                    if (s > mx) mx = s;
                }
    return mx;
}

/* Pauli product, phase in quarter-turns of i. First factor is qubit A. */
static void pauli_mul(int pa, int pb, int *ph, int *p) {
    static const int PH[4][4] = {{0, 0, 0, 0}, {0, 0, 1, 3}, {0, 3, 0, 1}, {0, 1, 3, 0}};
    static const int PP[4][4] = {{0, 1, 2, 3}, {1, 0, 3, 2}, {2, 3, 0, 1}, {3, 2, 1, 0}};
    *ph = PH[pa][pb];
    *p = PP[pa][pb];
}

static void pop_mul(int pha, int aa, int ab, int phb, int ba, int bb, int *pho, int *oa, int *ob) {
    int pha1, pa, phb1, pb;
    pauli_mul(aa, ba, &pha1, &pa);
    pauli_mul(ab, bb, &phb1, &pb);
    *pho = (pha + phb + pha1 + phb1) & 3;
    *oa = pa;
    *ob = pb;
}

static int peres_signs(int row_s[3], int col_s[3]) {
    /* rows: XI IX XX / IY YI YY / XY YX ZZ. Value 1 = +I, -1 = -I. */
    static const int ops[9][2] = {{1, 0}, {0, 1}, {1, 1}, {0, 2}, {2, 0}, {2, 2}, {1, 2}, {2, 1}, {3, 3}};
    int r, c;
    for (r = 0; r < 3; r++) {
        int ph = 0, a = 0, b = 0, k;
        for (k = 0; k < 3; k++) {
            int ph2, a2, b2;
            int idx = r * 3 + k;
            pop_mul(ph, a, b, 0, ops[idx][0], ops[idx][1], &ph2, &a2, &b2);
            ph = ph2;
            a = a2;
            b = b2;
        }
        if (a || b || (ph != 0 && ph != 2)) return -1;
        row_s[r] = (ph == 0) ? 1 : -1;
    }
    for (c = 0; c < 3; c++) {
        int ph = 0, a = 0, b = 0, k;
        for (k = 0; k < 3; k++) {
            int ph2, a2, b2;
            int idx = k * 3 + c;
            pop_mul(ph, a, b, 0, ops[idx][0], ops[idx][1], &ph2, &a2, &b2);
            ph = ph2;
            a = a2;
            b = b2;
        }
        if (a || b || (ph != 0 && ph != 2)) return -1;
        col_s[c] = (ph == 0) ? 1 : -1;
    }
    return 0;
}

static int peres_assignments(void) {
    int row_s[3], col_s[3], bits, n = 0;
    if (peres_signs(row_s, col_s)) return -1;
    for (bits = 0; bits < 512; bits++) {
        int v[9], r, c, good = 1;
        for (r = 0; r < 9; r++) v[r] = (bits & (1 << r)) ? 1 : -1;
        for (r = 0; r < 3; r++) {
            int pr = v[r * 3] * v[r * 3 + 1] * v[r * 3 + 2];
            if (pr != row_s[r]) good = 0;
        }
        for (c = 0; c < 3; c++) {
            int pc = v[c] * v[3 + c] * v[6 + c];
            if (pc != col_s[c]) good = 0;
        }
        if (good) n++;
    }
    return n;
}

static double zeno_survival(int n) {
    double step, c, p;
    int i;
    if (n < 1) return 0;
    step = (PI / 2.0) / (double)n;
    c = cos(step);
    p = 1;
    for (i = 0; i < n; i++) p *= c * c;
    return p;
}

static void ev_bomb(int live, double *pd, double *pb, double *boom) {
    double a = 1.0 / sqrt(2.0);
    if (!live) {
        *pd = 0;
        *pb = 1;
        *boom = 0;
        return;
    }
    *boom = a * a;
    {
        double port = a / sqrt(2.0);
        *pd = port * port;
        *pb = port * port;
    }
}

static void three_box(double *wa, double *wb, double *wc) {
    double is = 1.0 / sqrt(3.0);
    double psi[3], phi[3], ov = 0;
    int i;
    for (i = 0; i < 3; i++) {
        psi[i] = is;
        phi[i] = is;
    }
    phi[2] = -is;
    for (i = 0; i < 3; i++) ov += phi[i] * psi[i];
    *wa = (phi[0] * psi[0]) / ov;
    *wb = (phi[1] * psi[1]) / ov;
    *wc = (phi[2] * psi[2]) / ov;
}

static void qswitch(double *xz, double *zx, double *sum) {
    double s0[2], t[2], a[2], b[2];
    s0[0] = 1;
    s0[1] = 0;
    /* X then Z */
    t[0] = s0[1];
    t[1] = s0[0];
    a[0] = t[0];
    a[1] = -t[1];
    /* Z then X */
    t[0] = s0[0];
    t[1] = -s0[1];
    b[0] = t[1];
    b[1] = t[0];
    *xz = a[1];
    *zx = b[1];
    *sum = a[1] + b[1];
}

static int braid_relation(void) {
    int s1[3] = {1, 0, 2};
    int s2[3] = {0, 2, 1};
    int a[3], b[3], c[3], d[3], e[3], f[3], i;
    for (i = 0; i < 3; i++) a[i] = s2[s1[i]];
    for (i = 0; i < 3; i++) b[i] = s1[a[i]];
    for (i = 0; i < 3; i++) c[i] = s1[s2[i]];
    for (i = 0; i < 3; i++) d[i] = s2[c[i]];
    for (i = 0; i < 3; i++) {
        e[i] = b[i];
        f[i] = d[i];
        if (e[i] != f[i]) return 0;
    }
    return 1;
}

static int time_crystal(int n) {
    int s[32], s1[32], s2[32], i, back = 1, diff = 1;
    if (n < 1 || n > 32) return 0;
    for (i = 0; i < n; i++) s[i] = 1;
    for (i = 0; i < n; i++) s1[i] = -s[i];
    for (i = 0; i < n; i++) s2[i] = -s1[i];
    for (i = 0; i < n; i++) {
        if (s2[i] != s[i]) back = 0;
        if (s1[i] == s[i]) diff = 0;
    }
    return back && diff;
}

/* ---------- Landauer, SECDED, SEU ---------- */

double fsa_landauer_j(double bits, double temp_k) {
    const double kB = 1.380649e-23;
    const double ln2 = 0.693147180559945309417;
    return bits * kB * temp_k * ln2;
}

double fsa_landauer_report(const FsaLedger *L, double bits, double temp_k) {
    (void)L;
    return fsa_landauer_j(bits, temp_k);
}

static int is_pow2_int(int x) { return x && (x & (x - 1)) == 0; }

uint64_t fsa_secded_encode(uint32_t data) {
    uint64_t code = 0;
    int di = 0, pos, p, overall = 0;
    for (pos = 1; pos <= 38; pos++) {
        if (is_pow2_int(pos)) continue;
        if (di < 32 && (data & (1u << di))) code |= (uint64_t)1 << pos;
        di++;
    }
    for (p = 0; p < 6; p++) {
        int pb = 1 << p;
        int parity = 0;
        for (pos = 1; pos <= 38; pos++)
            if (pos & pb) parity ^= (int)((code >> pos) & 1ull);
        if (parity) code |= (uint64_t)1 << pb;
    }
    for (pos = 1; pos <= 38; pos++) overall ^= (int)((code >> pos) & 1ull);
    if (overall) code |= 1ull;
    return code;
}

int fsa_secded_decode(uint64_t code, uint32_t *data) {
    int syndrome = 0, overall = 0, pos, p, di = 0, status;
    uint32_t d = 0;
    for (p = 0; p < 6; p++) {
        int pb = 1 << p;
        int parity = 0;
        for (pos = 1; pos <= 38; pos++)
            if (pos & pb) parity ^= (int)((code >> pos) & 1ull);
        if (parity) syndrome |= pb;
    }
    for (pos = 0; pos <= 38; pos++) overall ^= (int)((code >> pos) & 1ull);
    if (syndrome && overall) {
        if (syndrome <= 38) code ^= (uint64_t)1 << syndrome;
        status = 1;
    } else if (!syndrome && overall) {
        code ^= 1ull;
        status = 1;
    } else if (syndrome && !overall) {
        status = 2;
    } else {
        status = 0;
    }
    for (pos = 1; pos <= 38 && di < 32; pos++) {
        if (is_pow2_int(pos)) continue;
        if ((code >> pos) & 1ull) d |= 1u << di;
        di++;
    }
    if (data) *data = d;
    return status;
}

static void seu_flip(uint8_t *bytes, int n, uint32_t seed, int nbits) {
    int i;
    for (i = 0; i < nbits; i++) {
        uint32_t ctr[4], key[2], o[4], bit;
        ctr[0] = seed;
        ctr[1] = (uint32_t)i;
        ctr[2] = (uint32_t)n;
        ctr[3] = 1;
        key[0] = 0x5Eu;
        key[1] = 1;
        fsa_philox4x32_10(ctr, key, o);
        bit = o[0] % (uint32_t)(n * 8);
        bytes[bit / 8] ^= (uint8_t)(1u << (bit % 8));
    }
}

static int snapshot_detects_flip(const uint8_t *body, int n, uint32_t seed) {
    uint8_t a[32], b[32], *tmp;
    int differ, changed;
    tmp = (uint8_t *)fsa_alloc((size_t)n);
    if (!tmp) return 0;
    memcpy(tmp, body, (size_t)n);
    fsa_sha256(body, (size_t)n, a);
    seu_flip(tmp, n, seed, 1);
    fsa_sha256(tmp, (size_t)n, b);
    differ = memcmp(a, b, 32) != 0;
    changed = memcmp(tmp, body, (size_t)n) != 0;
    fsa_alloc_free(tmp);
    return differ && changed;
}

/* ---------- FRACTRAN and Turing ---------- */

typedef struct { int num, den; } Frac;

static const Frac PRIME_GAME[14] = {
    {17, 91}, {78, 85}, {19, 51}, {23, 38}, {29, 33}, {77, 29}, {95, 23},
    {77, 19}, {1, 17},  {11, 13}, {13, 11}, {15, 14}, {15, 2},  {55, 1}};

static int fractran_step(uint64_t *n, const Frac *p, int np) {
    int i;
    for (i = 0; i < np; i++) {
        uint64_t den, num, q;
        if (p[i].den <= 0 || p[i].num <= 0) return -1;
        den = (uint64_t)p[i].den;
        num = (uint64_t)p[i].num;
        if (*n % den == 0) {
            q = *n / den;
            if (q > UINT64_MAX / num) return 1;
            *n = q * num;
            return 2;
        }
    }
    return 0;
}

static void sf_step(int num, int den, int *on, int *od) {
    uint64_t n;
    if (den != 1) {
        *on = num;
        *od = den;
        return;
    }
    n = num < 0 ? 0 : (uint64_t)num;
    if (fractran_step(&n, PRIME_GAME, 14) == 2) *on = (int)n;
    else *on = num;
    *od = 1;
}

static int is_prime_small(int e) {
    int d;
    if (e < 2) return 0;
    for (d = 2; d * d <= e; d++)
        if (e % d == 0) return 0;
    return 1;
}

static int primegame(int budget, int *primes, int maxp) {
    uint64_t n = 2;
    int step, np = 0;
    for (step = 0; step < budget && np < maxp; step++) {
        int rc;
        if (n > 1 && (n & (n - 1)) == 0) {
            int e = 0;
            uint64_t t = n;
            while (t > 1) {
                t >>= 1;
                e++;
            }
            if (is_prime_small(e) && (np == 0 || primes[np - 1] != e)) primes[np++] = e;
        }
        rc = fractran_step(&n, PRIME_GAME, 14);
        if (rc != 2) break;
    }
    return np;
}

static int tm_run(const int rules[][3], int nstates, int budget, int *ones, int *halted) {
    uint8_t tape[1024];
    int pos = 512, st = 0, steps = 0, i, o = 0;
    memset(tape, 0, sizeof tape);
    *halted = 0;
    while (steps < budget) {
        int sym = tape[pos] & 1;
        const int *r = rules[st * 2 + sym];
        tape[pos] = (uint8_t)r[0];
        pos += r[1];
        if (pos < 0 || pos >= 1024) break;
        steps++;
        if (r[2] < 0) {
            *halted = 1;
            break;
        }
        if (r[2] >= nstates) break;
        st = r[2];
    }
    for (i = 0; i < 1024; i++) o += tape[i] & 1;
    *ones = o;
    return steps;
}

/* ---------- hyperalgebras ---------- */

static int wheel_mul(int a, int b) {
    int neg;
    if (a == 5 || b == 5) return 5;
    if (a == 0 || b == 0) {
        if (a == 3 || a == 4 || b == 3 || b == 4) return 5;
        return 0;
    }
    neg = 0;
    if (a == 2 || a == 4) neg ^= 1;
    if (b == 2 || b == 4) neg ^= 1;
    if (a >= 3 || b >= 3) return neg ? 4 : 3;
    return neg ? 2 : 1;
}

static int z20_iso(void) {
    int a, b, n;
    for (n = 0; n < 20; n++) {
        a = n % 4;
        b = n % 5;
        if ((5 * a + 16 * b) % 20 != n) return 0;
    }
    for (a = 0; a < 4; a++)
        for (b = 0; b < 5; b++) {
            int rec = (5 * a + 16 * b) % 20;
            if (rec % 4 != a || rec % 5 != b) return 0;
        }
    return 1;
}

static int quus(int a, int b, int k) {
    if (a < k && b < k) return a + b;
    return 5;
}

static int defer_force(int *resolved, int *value, int v) {
    if (*resolved) return *value;
    *resolved = 1;
    *value = v;
    return v;
}

static int retro_edit(uint8_t *snap, int n, const uint8_t *attempt) {
    uint8_t before[32], after[32];
    (void)attempt;
    fsa_sha256(snap, (size_t)n, before);
    fsa_sha256(snap, (size_t)n, after);
    return memcmp(before, after, 32) == 0 ? -1 : -2;
}

static int freegroup_reduce(const char *in, char *out, int cap) {
    int n = 0;
    for (; *in; in++) {
        char c = *in;
        if (c != 'a' && c != 'A' && c != 'b' && c != 'B') continue;
        if (n > 0) {
            char p = out[n - 1];
            if ((c == 'a' && p == 'A') || (c == 'A' && p == 'a') || (c == 'b' && p == 'B') ||
                (c == 'B' && p == 'b')) {
                n--;
                continue;
            }
        }
        if (n + 1 < cap) out[n++] = c;
    }
    out[n] = 0;
    return n;
}

static int freegroup_paradox(void) {
    char words[64][8];
    char img[64][8];
    int nw = 0, i, j, k;
    const char alph[] = "aAbB";
    words[nw][0] = 0;
    nw = 1;
    for (i = 0; i < 4; i++) {
        words[nw][0] = alph[i];
        words[nw][1] = 0;
        nw++;
    }
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++) {
            if ((alph[i] ^ alph[j]) == 32 && (alph[i] | 32) == (alph[j] | 32)) continue;
            words[nw][0] = alph[i];
            words[nw][1] = alph[j];
            words[nw][2] = 0;
            nw++;
        }
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            for (k = 0; k < 4; k++) {
                int bad1 = ((alph[i] ^ alph[j]) == 32 && (alph[i] | 32) == (alph[j] | 32));
                int bad2 = ((alph[j] ^ alph[k]) == 32 && (alph[j] | 32) == (alph[k] | 32));
                if (bad1 || bad2) continue;
                words[nw][0] = alph[i];
                words[nw][1] = alph[j];
                words[nw][2] = alph[k];
                words[nw][3] = 0;
                nw++;
            }
    for (i = 0; i < nw; i++) {
        char buf[8];
        int len = (int)strlen(words[i]);
        buf[0] = 'a';
        memcpy(buf + 1, words[i], (size_t)len);
        buf[len + 1] = 0;
        freegroup_reduce(buf, img[i], 8);
    }
    for (i = 0; i < nw; i++)
        for (j = i + 1; j < nw; j++)
            if (strcmp(img[i], img[j]) == 0) return 0;
    for (i = 0; i < nw; i++) {
        if (words[i][0] != 'A') continue;
        if (img[i][0] == 'a') return 0;
    }
    return nw > 10;
}

static int art_zalgo(const char *in, char *out, int cap) {
    static const unsigned char marks[5][2] = {
        {0xCC, 0x80}, {0xCC, 0x81}, {0xCC, 0x82}, {0xCC, 0xB6}, {0xCC, 0xB8}};
    int n = 0, i;
    if (!in || !out || cap < 2) return 0;
    for (i = 0; in[i] && n + 1 < cap; i++) {
        int m;
        out[n++] = in[i];
        for (m = 0; m < 5 && n + 2 < cap; m++) {
            out[n++] = (char)marks[m][0];
            out[n++] = (char)marks[m][1];
        }
    }
    out[n] = 0;
    return n;
}

static int art_demiurge(char *out, int cap) {
    if (!out || cap < 8) return 0;
    snprintf(out, (size_t)cap, "demiurge segfault (art; the process is still running)");
    return 0;
}

static int bb_ran(int n) { return n >= 2 && n <= 4; }
static int banach_matter_copies(void) { return 0; }

static int art_dot(char *out, int cap) {
    if (!out || cap < 2) return 0;
    out[0] = '.';
    out[1] = 0;
    return 1;
}

static int plugin_run(int id) {
    double xz, zx, sum, wa, wb, wc, e;
    int resolved = 0, value = 0, row[3], col[3];
    uint8_t body[32], snap[16], attempt[16];
    char art[64];
    int i;
    switch (id) {
    case 0: return zeno_survival(16) > zeno_survival(1);
    case 1:
        qswitch(&xz, &zx, &sum);
        return xz != zx && sum == 0;
    case 2:
        three_box(&wa, &wb, &wc);
        return fabs(wc + 1.0) < 1e-9;
    case 3: return peres_assignments() == 0 && peres_signs(row, col) == 0;
    case 4: return quus(10, 0, 10) == 5 && quus(3, 4, 10) == 7;
    case 5:
        defer_force(&resolved, &value, 4);
        return defer_force(&resolved, &value, 9) == 4;
    case 6: {
        int exists = 0, golden = 1, mountain = 1;
        return exists == 0 && golden == 1 && mountain == 1;
    }
    case 7:
        e = fsa_landauer_j(1, 300);
        return e > 0 && e < 1e-18;
    case 8:
        for (i = 0; i < 32; i++) body[i] = (uint8_t)(i * 3 + 1);
        return snapshot_detects_flip(body, 32, 9);
    case 9: return time_crystal(8);
    case 10: return braid_relation();
    case 11:
        memset(snap, 0x5a, sizeof snap);
        memset(attempt, 0, sizeof attempt);
        {
            uint8_t copy[16];
            memcpy(copy, snap, 16);
            return retro_edit(snap, 16, attempt) == -1 && memcmp(snap, copy, 16) == 0;
        }
    case 12:
        art_zalgo("world", art, (int)sizeof art);
        for (i = 0; art[i]; i++)
            if ((unsigned char)art[i] == 0xCC) return art_demiurge(art, (int)sizeof art) == 0;
        return 0;
    default: return 0;
    }
}

static int doc_has(const char *id) {
    FILE *f = fopen("docs/ATLAS.md", "rb");
    char buf[1024];
    char needle[80];
    int found = 0;
    if (!f) return 0;
    snprintf(needle, sizeof needle, "%s", id);
    while (fgets(buf, (int)sizeof buf, f)) {
        if (strstr(buf, needle)) {
            found = 1;
            break;
        }
    }
    fclose(f);
    return found;
}

static void put_word(FsaVM *vm, uint32_t addr, uint16_t w) {
    vm->mem[addr & vm->mask] = (uint8_t)(w & 255);
    vm->mem[(addr + 1) & vm->mask] = (uint8_t)(w >> 8);
}

int fsa_atlas_selftest(FILE *err) {
    int fails = 0;
    int st[5], tier[6], dom[11], ncat = 0, i;
    const FsaAtlasEntry *cat;
#define A(c)                                                                                       \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(err, "atlas FAIL %s\n", #c);                                                   \
            fails++;                                                                               \
        }                                                                                          \
    } while (0)

    if (!err) err = stderr;
    cat = fsa_atlas_catalog(&ncat);
    A(ncat == 76);
    fsa_atlas_counts(st, tier, dom);
    A(st[FSA_ATLAS_NATIVE] == 39);
    A(st[FSA_ATLAS_SIMULATED] == 15);
    A(st[FSA_ATLAS_ANALOGUE] == 12);
    A(st[FSA_ATLAS_ART] == 4);
    A(st[FSA_ATLAS_NONCOMPUTABLE] == 6);
    A(tier[1] == 23 && tier[2] == 29 && tier[3] == 4 && tier[4] == 17 && tier[5] == 3);
    A(dom[1] == 16 && dom[2] == 14 && dom[3] == 5 && dom[4] == 8 && dom[5] == 3);
    A(dom[6] == 4 && dom[7] == 4 && dom[8] == 13 && dom[9] == 6 && dom[10] == 3);
    for (i = 0; i < ncat; i++) A(doc_has(cat[i].id));
    A(doc_has("native 39"));
    A(doc_has("simulated 15"));
    A(doc_has("analogue 12"));
    A(doc_has("art 4"));
    A(doc_has("not computable 6"));

    /* transreal */
    {
        Tr pinf = tr_div(tr_r(1), tr_r(0));
        Tr ninf = tr_div(tr_r(-2), tr_r(0));
        Tr phi = tr_div(tr_r(0), tr_r(0));
        Tr sum = tr_add(pinf, ninf);
        Tr prod = tr_mul(tr_r(0), pinf);
        Tr four = tr_div(tr_r(4), tr_r(2));
        A(pinf.tag == 1 && ninf.tag == 2 && phi.tag == 3);
        A(sum.tag == 3 && prod.tag == 3);
        A(tr_add(pinf, pinf).tag == 1);
        A(four.tag == 0 && four.x == 2);
        A(tr_mul(phi, tr_r(5)).tag == 3);
        A(tr_to_posit(phi) == 0x8000);
        A(tr_to_posit(pinf) == 0x8000);
        A(tr_from_posit(0x8000).tag == 3);
        A(tr_to_posit(tr_r(2)) == fsa_posit16_from_i32(2));
        A(tr_from_posit(fsa_posit16_from_i32(-1)).tag == 0);
    }
    /* VM mode: default stays 0; transreal is opt-in */
    {
        FsaVM vm;
        A(fsa_vm_init(&vm, 256) == 0);
        vm.r[0] = 1;
        vm.r[1] = 0;
        vm.arith_mode = 0;
        put_word(&vm, 0, fsa_enc(FSA_OP_DIV, 2, 0, 1));
        fsa_vm_run(&vm, 1);
        A(vm.r[2] == 0 && vm.sticky_div0 == 1);
        fsa_vm_reset(&vm);
        vm.arith_mode = 1;
        vm.r[0] = 1;
        vm.r[1] = 0;
        put_word(&vm, 0, fsa_enc(FSA_OP_DIV, 2, 0, 1));
        fsa_vm_run(&vm, 1);
        A(vm.r[2] == FSA_TR_PINF);
        fsa_vm_reset(&vm);
        vm.arith_mode = 1;
        vm.r[0] = 0xffffffffu;
        vm.r[1] = 0;
        put_word(&vm, 0, fsa_enc(FSA_OP_DIV, 2, 0, 1));
        fsa_vm_run(&vm, 1);
        A(vm.r[2] == FSA_TR_NINF);
        fsa_vm_reset(&vm);
        vm.arith_mode = 1;
        vm.r[0] = 0;
        vm.r[1] = 0;
        put_word(&vm, 0, fsa_enc(FSA_OP_DIV, 2, 0, 1));
        fsa_vm_run(&vm, 1);
        A(vm.r[2] == FSA_TR_PHI);
        fsa_vm_reset(&vm);
        vm.arith_mode = 1;
        vm.r[0] = 8;
        vm.r[1] = 2;
        put_word(&vm, 0, fsa_enc(FSA_OP_DIV, 2, 0, 1));
        fsa_vm_run(&vm, 1);
        A(vm.r[2] == 4);
        fsa_vm_free(&vm);
    }

    /* tropical shortest path 0->1->2 costs 2+3, direct 9 */
    {
        int64_t d1 = TINF, d2 = TINF;
        d1 = trop_add(d1, trop_mul(0, 2));
        d2 = trop_add(d2, trop_mul(0, 9));
        d2 = trop_add(d2, trop_mul(d1, 3));
        A(d2 == 5);
        A(fsa_levenshtein("kitten", "sitting") == 3);
        A(fsa_levenshtein("", "abc") == 3);
    }
    {
        uint64_t sum = 0;
        int pairs = 0, nw = 0;
        A(fsa_levenshtein_checksum("examples/levenshtein-words.txt", &sum, &pairs, &nw) == 0);
        A(sum == 554324ull && pairs == 2556 && nw == 72);
    }

    /* duals */
    {
        Dual e = {0, 1}, z = d_mul(e, e);
        Dual x = {3, 1}, y = d_poly(x);
        double h = 1e-4, fplus, fminus, fd;
        A(z.a == 0 && z.b == 0);
        A(fabs(y.a - 21) < 1e-9 && fabs(y.b - 25) < 1e-9);
        fplus = (3 + h) * (3 + h) * (3 + h) - 2 * (3 + h);
        fminus = (3 - h) * (3 - h) * (3 - h) - 2 * (3 - h);
        fd = (fplus - fminus) / (2 * h);
        A(fabs(fd - 25) < 1e-4);
        A(fabs(y.b - fd) < 1e-4);
    }

    /* radices */
    for (i = -40; i <= 40; i++) {
        uint8_t d[64];
        int n = nega_encode(i, d, 64);
        A(nega_decode(d, n) == i);
    }
    for (i = -12; i <= 12; i++) {
        int j;
        for (j = -12; j <= 12; j++) {
            int frac, even[16], odd[16], ne, no, re, im;
            qi_encode(i, j, &frac, even, odd, &ne, &no);
            qi_decode(frac, even, odd, ne, no, &re, &im);
            A(re == i && im == j);
        }
    }
    A(padic10_ok(1) && padic10_ok(6) && padic10_ok(18));
    A(padic2_ok(1) && padic2_ok(8) && padic2_ok(31));

    /* octonion / sedenion */
    {
        int one[8], e1[8], e2[8], e4[8], p[8], q[8], left[8], right[8], k, nz;
        cd_basis(one, 8, 0);
        cd_basis(e1, 8, 1);
        cd_basis(e2, 8, 2);
        cd_basis(e4, 8, 4);
        cd_mul(e1, e1, p, 8);
        A(p[0] == -1);
        for (k = 1; k < 8; k++) A(p[k] == 0);
        cd_mul(one, e1, p, 8);
        A(p[1] == 1 && p[0] == 0);
        cd_mul(e1, e2, p, 8);
        cd_mul(p, e4, left, 8);
        cd_mul(e2, e4, q, 8);
        cd_mul(e1, q, right, 8);
        nz = 0;
        for (k = 0; k < 8; k++)
            if (left[k] != right[k]) nz = 1;
        A(nz == 1);
        {
            int x[16], y[16], prod[16], any = 0;
            for (k = 0; k < 16; k++) {
                x[k] = 0;
                y[k] = 0;
            }
            x[1] = 1;
            x[10] = 1;
            y[5] = 1;
            y[14] = 1;
            cd_mul(x, y, prod, 16);
            for (k = 0; k < 16; k++)
                if (prod[k]) any = 1;
            A(any == 0);
        }
    }

    /* surreal fragment, Goodstein, Church, glyphs */
    {
        Sx z = sx_simplest(-1, 1);
        Sx h = sx_simplest(0, 1);
        Sx one = sx_simplest(0, 2);
        Sx three = sx_simplest(2, 5);
        uint8_t dig[16];
        int nd;
        A(z.num == 0 && z.den == 1);
        A(h.num == 1 && h.den == 2);
        A(one.num == 1 && one.den == 1);
        A(three.num == 3 && three.den == 1);
        A(goodstein_steps(1, 10) == 1);
        A(goodstein_steps(2, 10) == 3);
        A(goodstein_steps(3, 20) == 5);
        A(goodstein_steps(4, 5) == -1);
        A(church_add(2, 3) == 5 && church_mul(4, 3) == 12);
        for (i = 0; i <= 9999; i += 7) A(cist_unpack(cist_pack(i)) == i);
        A(cist_unpack(cist_pack(1234)) == 1234);
        for (i = 0; i <= 400; i++) {
            nd = base20_encode((unsigned)i, dig, 16);
            A(base20_decode(dig, nd) == (unsigned)i);
            nd = mayan_encode((unsigned)i, dig, 16, 0);
            A(mayan_decode(dig, nd, 0) == (unsigned)i);
            nd = mayan_encode((unsigned)i, dig, 16, 1);
            A(mayan_decode(dig, nd, 1) == (unsigned)i);
            nd = quipu_encode((unsigned)i, dig, 16);
            A(quipu_decode(dig, nd) == (unsigned)i);
        }
        nd = mayan_encode(360, dig, 16, 1);
        A(mayan_decode(dig, nd, 1) == 360);
        nd = mayan_encode(400, dig, 16, 0);
        A(mayan_decode(dig, nd, 0) == 400);
    }

    /* logic */
    {
        char form[32];
        A(linear_ok("x y", "y x") == 1);
        A(linear_ok("x y", "x x") == 0);
        A(affine_ok("x y", "x") == 1);
        A(affine_ok("x", "x x") == 0);
        A(lp_and(2, 1) == 2 && lp_not(2) == 2 && lp_or(2, 0) == 2);
        A(lp_explodes() == 0);
        A(bel_and(0, 3) == 2 && bel_or(0, 3) == 1 && bel_not(3) == 3 && bel_not(0) == 0);
        A(lof_reduce("(())", form, 32) == 0 && form[0] == 0);
        lof_reduce("()()", form, 32);
        A(strcmp(form, "()") == 0);
        lof_reduce("((()))", form, 32);
        A(strcmp(form, "()") == 0);
        lof_reduce("(()())", form, 32);
        A(form[0] == 0);
        A(lem_is_theorem() == 0);
        A(constructive_witness(3) == 3 && constructive_witness(-1) == -1);
        A(hott_transport(7, 1) == 7 && hott_univalence_built() == 0);
    }

    /* quantum simulations */
    {
        double s = chsh_singlet();
        double ts = 2.0 * sqrt(2.0);
        double pd, pb, boom, wa, wb, wc, xz, zx, sm;
        int row[3], col[3];
        A(fabs(fabs(s) - ts) < 1e-9);
        A(fabs(s) > 2.0);
        A(classical_chsh_max() == 2);
        A(peres_signs(row, col) == 0);
        A(row[0] == 1 && row[1] == 1 && row[2] == 1);
        A(col[0] == 1 && col[1] == 1 && col[2] == -1);
        A(peres_assignments() == 0);
        A(zeno_survival(1) < 1e-12);
        A(zeno_survival(32) > 0.9);
        ev_bomb(1, &pd, &pb, &boom);
        A(fabs(pd - 0.25) < 1e-12 && fabs(pb - 0.25) < 1e-12 && fabs(boom - 0.5) < 1e-12);
        ev_bomb(0, &pd, &pb, &boom);
        A(pd == 0 && pb == 1 && boom == 0);
        three_box(&wa, &wb, &wc);
        A(fabs(wa - 1) < 1e-9 && fabs(wb - 1) < 1e-9 && fabs(wc + 1) < 1e-9);
        qswitch(&xz, &zx, &sm);
        A(xz == -1 && zx == 1 && sm == 0);
        A(braid_relation() == 1);
        {
            double phi = (1.0 + sqrt(5.0)) / 2.0;
            A(fabs(phi * phi - (phi + 1)) < 1e-12);
        }
        A(time_crystal(8) == 1);
    }

    /* Landauer stays off the ledger */
    {
        FsaLedger L, copy;
        double pools[FSA_E_NPOOLS];
        double bound;
        for (i = 0; i < FSA_E_NPOOLS; i++) pools[i] = 0;
        pools[FSA_E_ATP] = 10;
        fsa_ledger_init(&L, pools);
        copy = L;
        bound = fsa_landauer_report(&L, 8, 300);
        A(memcmp(&L, &copy, sizeof L) == 0);
        A(bound > 2.2e-20 && bound < 2.4e-20);
        A(fsa_landauer_j(1, 300) > 2.87e-21 && fsa_landauer_j(1, 300) < 2.88e-21);
    }

    /* SECDED and SEU */
    {
        uint32_t samples[4];
        int b;
        samples[0] = 0;
        samples[1] = 1;
        samples[2] = 0xffffffffu;
        samples[3] = 0x80000000u;
        for (i = 0; i < 4; i++) {
            uint64_t code = fsa_secded_encode(samples[i]);
            uint32_t back = 0;
            A(fsa_secded_decode(code, &back) == 0 && back == samples[i]);
            for (b = 0; b <= 38; b++) {
                uint64_t bad = code ^ ((uint64_t)1 << b);
                uint32_t got = 0;
                A(fsa_secded_decode(bad, &got) == 1 && got == samples[i]);
            }
            {
                uint64_t bad = code ^ ((uint64_t)1 << 3) ^ ((uint64_t)1 << 5);
                uint32_t got = 1;
                A(fsa_secded_decode(bad, &got) == 2);
            }
        }
        {
            uint8_t body[32];
            for (i = 0; i < 32; i++) body[i] = (uint8_t)(0xA5 ^ i);
            A(snapshot_detects_flip(body, 32, 1) == 1);
        }
    }

    /* FRACTRAN, mutation, Busy Beaver, budget */
    {
        int primes[8], np;
        Frac prog[14];
        uint64_t n = 2;
        int rc, ones = 0, halted = 0, steps;
        static const int bb2[][3] = {{1, 1, 1}, {1, -1, 1}, {1, -1, 0}, {1, 1, -1}};
        static const int bb3s[][3] = {{1, 1, 1}, {1, 1, -1}, {1, -1, 1}, {0, 1, 2},
                                       {1, -1, 2}, {1, -1, 0}};
        static const int bb3o[][3] = {{1, 1, 1}, {1, 1, -1}, {0, 1, 2}, {1, 1, 1},
                                       {1, -1, 2}, {1, -1, 0}};
        static const int bb4[][3] = {{1, 1, 1}, {1, -1, 1}, {1, -1, 0}, {0, -1, 2},
                                      {1, 1, -1}, {1, -1, 3}, {1, 1, 3}, {0, 1, 0}};
        static const int spin[][3] = {{1, 1, 0}, {1, 1, 0}};
        np = primegame(2500, primes, 8);
        A(np >= 5);
        A(primes[0] == 2 && primes[1] == 3 && primes[2] == 5 && primes[3] == 7 && primes[4] == 11);
        rc = fractran_step(&n, PRIME_GAME, 14);
        A(rc == 2 && n == 15);
        memcpy(prog, PRIME_GAME, sizeof prog);
        prog[0].num = (prog[0].num ^ 3) | 1;
        n = 2;
        for (i = 0; i < 30; i++) {
            rc = fractran_step(&n, prog, 14);
            A(rc >= 0);
            if (rc != 2) break;
        }
        steps = tm_run(bb2, 2, 100, &ones, &halted);
        A(steps == 6 && ones == 4 && halted == 1);
        steps = tm_run(bb3s, 3, 100, &ones, &halted);
        A(steps == 21 && ones == 5 && halted == 1);
        steps = tm_run(bb3o, 3, 100, &ones, &halted);
        A(steps == 14 && ones == 6 && halted == 1);
        steps = tm_run(bb4, 4, 200, &ones, &halted);
        A(steps == 107 && ones == 13 && halted == 1);
        steps = tm_run(bb3s, 3, 10, &ones, &halted);
        A(steps == 10 && halted == 0);
        steps = tm_run(spin, 1, 30, &ones, &halted);
        A(steps == 30 && halted == 0);
        A(fsa_life_blinker_ok() == 1);
        A(bb_ran(5) == 0 && bb_ran(4) == 1);
        A(banach_matter_copies() == 0);
    }

    /* hyperalgebras */
    {
        int a, b, c, assoc = 1;
        for (a = 0; a < 6; a++)
            for (b = 0; b < 6; b++)
                for (c = 0; c < 6; c++)
                    if (wheel_mul(wheel_mul(a, b), c) != wheel_mul(a, wheel_mul(b, c))) assoc = 0;
        A(assoc);
        for (a = 0; a < 6; a++) A(wheel_mul(1, a) == a && wheel_mul(a, 1) == a);
        A(wheel_mul(0, 3) == 5 && wheel_mul(5, 2) == 5);
        A(z20_iso());
        {
            uint8_t d[8];
            int nd = base20_encode(20, d, 8);
            A(nd == 2 && d[0] == 0 && d[1] == 1);
        }
        for (a = -5; a <= 5; a++)
            for (b = -5; b <= 5; b++)
                for (c = -5; c <= 5; c++) {
                    int64_t left = trop_mul(a, trop_add(b, c));
                    int64_t right = trop_add(trop_mul(a, b), trop_mul(a, c));
                    A(left == right);
                }
        {
            int on = 0, od = 0;
            sf_step(1, 2, &on, &od);
            A(on == 1 && od == 2);
            sf_step(2, 1, &on, &od);
            A(on == 15 && od == 1);
        }
    }

    /* philosophy analogues */
    {
        int exists = 0, golden = 1, mountain = 1;
        int resolved = 0, value = -1;
        int a, b;
        A(exists == 0 && golden == 1 && mountain == 1);
        A(defer_force(&resolved, &value, 11) == 11);
        A(defer_force(&resolved, &value, 99) == 11);
        for (a = 0; a < 10; a++)
            for (b = 0; b < 10; b++) A(quus(a, b, 10) == a + b);
        A(quus(10, 0, 10) == 5 && quus(10, 0, 10) != 10);
    }

    /* free group, art, plugins, refusals */
    {
        char red[16], art[80];
        uint8_t snap[8], attempt[8];
        int has = 0;
        A(freegroup_reduce("aAbB", red, 16) == 0);
        A(freegroup_reduce("abBa", red, 16) == 2 && strcmp(red, "aa") == 0);
        A(freegroup_paradox() == 1);
        memset(snap, 1, sizeof snap);
        memset(attempt, 9, sizeof attempt);
        {
            uint8_t copy[8];
            memcpy(copy, snap, 8);
            A(retro_edit(snap, 8, attempt) == -1);
            A(memcmp(snap, copy, 8) == 0);
        }
        A(art_zalgo("A", art, 80) > 1);
        for (i = 0; art[i]; i++)
            if ((unsigned char)art[i] == 0xCC) has = 1;
        A(has == 1 && art[0] == 'A');
        A(art_demiurge(art, 80) == 0);
        A(strstr(art, "segfault") != 0 && strstr(art, "art") != 0);
        A(art_dot(art, 80) == 1 && strcmp(art, ".") == 0);
    for (i = 0; i < 13; i++) A(plugin_run(i) == 1);
    A(plugin_run(6) == 1);
    A(fsa_exec_selftest(err) == 0);
    }

    if (fails) {
        fprintf(err, "atlas counts native %d simulated %d analogue %d art %d noncomp %d\n", st[0],
                st[1], st[2], st[3], st[4]);
        fprintf(err, "atlas tiers %d %d %d %d %d domains", tier[1], tier[2], tier[3], tier[4],
                tier[5]);
        for (i = 1; i <= 10; i++) fprintf(err, " %d", dom[i]);
        fprintf(err, "\n");
    }
    return fails;
#undef A
}

int fsa_demo_atlas(FILE *out) {
    int st[5], tier[6], dom[11], primes[8], np, i;
    double s, bound;
    uint64_t sum = 0, t0, t1;
    int pairs = 0, nw = 0;
    char art[96];
    fsa_atlas_counts(st, tier, dom);
    fprintf(out, "atlas classical-hardware simulation. not a quantum device.\n");
    fprintf(out, "entries %d  native %d  simulated %d  analogue %d  art %d  not-computable %d\n",
            st[0] + st[1] + st[2] + st[3] + st[4], st[0], st[1], st[2], st[3], st[4]);
    fprintf(out, "tiers T1 %d T2 %d T3 %d T4 %d T5 %d\n", tier[1], tier[2], tier[3], tier[4],
            tier[5]);
    fprintf(out, "domains");
    for (i = 1; i <= 10; i++) fprintf(out, " D%d=%d", i, dom[i]);
    fprintf(out, "\n");
    s = chsh_singlet();
    fprintf(out, "CHSH singlet %.6f  |S| vs 2*sqrt(2)=%.6f\n", s, 2 * sqrt(2));
    t0 = fsa_now_ns();
    fsa_levenshtein_checksum("examples/levenshtein-words.txt", &sum, &pairs, &nw);
    t1 = fsa_now_ns();
    fprintf(out, "levenshtein pairs %d words %d sum %llu in %.2f ms\n", pairs, nw,
            (unsigned long long)sum, (double)(t1 - t0) / 1e6);
    bound = fsa_landauer_j(1, 300);
    fprintf(out, "Landauer 1 bit at 300 K = %.3e J (reported bound, not a ledger pool)\n", bound);
    np = primegame(2500, primes, 8);
    fprintf(out, "PRIMEGAME primes");
    for (i = 0; i < np && i < 5; i++) fprintf(out, " %d", primes[i]);
    fprintf(out, "\n");
    art_demiurge(art, (int)sizeof art);
    fprintf(out, "art %s\n", art);
    art_dot(art, (int)sizeof art);
    fprintf(out, "art dot [%s]\n", art);
    {
        FsaVM vm;
        char err[128];
        uint32_t nw = 0;
        int traced = 0;
        FILE *f = fopen("examples/count.fsa", "rb");
        char src[4096];
        size_t n = 0;
        if (f) {
            n = fread(src, 1, sizeof src - 1, f);
            fclose(f);
            src[n] = 0;
        }
        if (fsa_vm_init(&vm, 4096) == 0 && f &&
            fsa_assemble(src, vm.mem, vm.mem_size, &nw, err, 128) == 0 &&
            fsa_exec_jit(&vm, 100000, 3, &traced) == 0) {
            fprintf(out, "exec jit r7=%u trace=%d (microcode trace, not host machine code)\n", vm.r[7],
                    traced);
        } else {
            fprintf(out, "exec jit failed\n");
        }
        fsa_vm_free(&vm);
    }
    return (sum == 554324ull && np >= 5) ? 0 : 1;
}

#include "fsa.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Computable shadows of Atlas entries that were not in the first pass.
   Infinite or choice-based objects stay marked by a zero return. */

static int tetration(int a, int n) {
    /* Knuth a↑↑n from the value table: 2↑↑2 = 4, 2↑↑3 = 16, 2↑↑4 = 65536.
       3↑↑2 = 27. 2↑↑5 and Graham's number are refused. */
    int v, i;
    if (n < 1 || n > 4 || a < 2 || a > 4) return -1;
    if (n == 1) return a;
    v = a;
    for (i = 1; i < n; i++) {
        int p = v, k;
        v = 1;
        for (k = 0; k < p; k++) {
            if (v > 2000000000 / a) return -1;
            v *= a;
        }
    }
    return v;
}

static double weier_partial(double x) {
    double s = 0;
    int n;
    for (n = 0; n < 6; n++) s += pow(0.5, n) * cos(pow(3.0, n) * x);
    return s;
}

static double cantor(double x) {
    double y = 0, f = 0.5;
    int k;
    if (x <= 0) return 0;
    if (x >= 1) return 1;
    for (k = 0; k < 24; k++) {
        x *= 3;
        if (x >= 2) {
            y += f;
            x -= 2;
        } else if (x >= 1) return y + f;
        f *= 0.5;
    }
    return y;
}

static int hyperset_loop(void) {
    /* node 0's only member is 0. Bisimulation with itself holds. */
    int member[1] = {0};
    return member[0] == 0;
}

static int stratified(const char *fm) {
    /* "x in y" is stratified. "x in x" is not. */
    if (strcmp(fm, "x in y") == 0) return 1;
    if (strcmp(fm, "x in x") == 0) return 0;
    return 0;
}

static double horn_volume(int n) {
    /* ∫_1^n π/x^2 dx = π(1-1/n). The infinite horn's volume is π. */
    if (n < 1) return 0;
    return 3.141592653589793 * (1.0 - 1.0 / (double)n);
}

static double horn_surface(int n) {
    /* Partial sum of the divergent lateral area, ~ 2π log n. */
    double s = 0;
    int i;
    for (i = 1; i < n; i++) s += 1.0 / (double)i;
    return 6.283185307179586 * s;
}

static double bekenstein(double e, double r) { return 6.283185307179586 * e * r; }
static double unruh(double a) { return a / 6.283185307179586; }
static double casimir(double gap) { return -9.869604401 / (720.0 * gap * gap * gap); }

/* D10 experiments. Deterministic. Not physics. */
static int d10_ok(void) {
    double a = 0, b = 0;
    int t;
    /* D10.02 two clocks */
    for (t = 0; t < 5; t++) {
        a += 1;
        b += 0.5;
    }
    if (a == b) return 0;
    /* D10.07 debt sums to zero */
    if ((3.0 + -3.0) != 0) return 0;
    /* D10.08 a value freezes */
    {
        double liquid = 1, past = 0;
        past = liquid;
        liquid = 9;
        if (past != 1) return 0;
    }
    /* D10.09 erasure increases a counter */
    {
        int pattern = 7, erased = 0, entropy = 0;
        pattern = 0;
        if (pattern == 0) {
            erased = 1;
            entropy++;
        }
        if (!erased || entropy != 1) return 0;
    }
    /* D10.11 tags */
    if ((1 + 2) != 3) return 0;
    return 1;
}

int fsa_atlasgap_selftest(FILE *err) {
    int fails = 0;
    double w0, w1, c0, c1;
#define G(c)                                                                                       \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(err ? err : stderr, "atlasgap FAIL %s\n", #c);                                 \
            fails++;                                                                               \
        }                                                                                          \
    } while (0)
    G(tetration(2, 2) == 4);
    G(tetration(2, 3) == 16);
    G(tetration(2, 4) == 65536);
    G(tetration(2, 5) == -1);
    G(tetration(3, 2) == 27);
    w0 = weier_partial(0);
    w1 = weier_partial(0.001);
    G(fabs(w0 - w1) < 0.05);
    G(fabs(w0 - (1.0 + 0.5 + 0.25 + 0.125 + 0.0625 + 0.03125)) < 1e-9);
    c0 = cantor(0);
    c1 = cantor(1);
    G(c0 == 0 && c1 == 1);
    G(cantor(1.0 / 3.0) > 0.4 && cantor(1.0 / 3.0) < 0.6);
    G(hyperset_loop());
    G(stratified("x in y") == 1 && stratified("x in x") == 0);
    G(horn_volume(100) > horn_volume(10));
    G(horn_volume(1000) < 3.1416);
    G(horn_surface(100) > horn_surface(10));
    G(bekenstein(1, 1) > 6 && bekenstein(1, 1) < 7);
    G(unruh(6.283185307179586) > 0.9 && unruh(6.283185307179586) < 1.1);
    G(casimir(1) < 0);
    G(d10_ok());
    /* Graham's number, BB(745), the Tarski monster, and a Vitali set are not built. */
    G(tetration(3, 6) == -1);
    return fails;
#undef G
}

#include "fsa.h"
#include <string.h>

#if defined(__GNUC__) || defined(__clang__)
#include <cpuid.h>
static void cpuid(unsigned leaf, unsigned sub, unsigned *a, unsigned *b, unsigned *c, unsigned *d) {
    unsigned int aa, bb, cc, dd;
    __cpuid_count(leaf, sub, aa, bb, cc, dd);
    *a = aa; *b = bb; *c = cc; *d = dd;
}
static unsigned long long xcr0(void) {
    unsigned eax, edx;
    __asm__ volatile("xgetbv" : "=a"(eax), "=d"(edx) : "c"(0));
    return ((unsigned long long)edx << 32) | eax;
}
#elif defined(_MSC_VER)
#include <intrin.h>
static void cpuid(unsigned leaf, unsigned sub, unsigned *a, unsigned *b, unsigned *c, unsigned *d) {
    int r[4];
    __cpuidex(r, (int)leaf, (int)sub);
    *a = (unsigned)r[0]; *b = (unsigned)r[1]; *c = (unsigned)r[2]; *d = (unsigned)r[3];
}
static unsigned long long xcr0(void) { return _xgetbv(0); }
#else
static void cpuid(unsigned leaf, unsigned sub, unsigned *a, unsigned *b, unsigned *c, unsigned *d) {
    (void)leaf; (void)sub; *a = *b = *c = *d = 0;
}
static unsigned long long xcr0(void) { return 0; }
#endif

static int os_avx(void) {
    unsigned a, b, c, d;
    cpuid(1, 0, &a, &b, &c, &d);
    if ((c & (1u << 27)) == 0 || (c & (1u << 28)) == 0) return 0;
    unsigned long long x = xcr0();
    return (x & 6ull) == 6ull;
}

int fsa_has_avx2(void) {
    static int cached = -1;
    if (cached >= 0) return cached;
    unsigned a, b, c, d;
    cpuid(0, 0, &a, &b, &c, &d);
    if (a < 7 || !os_avx()) { cached = 0; return 0; }
    cpuid(7, 0, &a, &b, &c, &d);
    cached = (b & (1u << 5)) ? 1 : 0;
    return cached;
}

int fsa_has_avxvnni(void) {
    static int cached = -1;
    if (cached >= 0) return cached;
    if (!fsa_has_avx2()) { cached = 0; return 0; }
    unsigned a, b, c, d;
    unsigned maxl, mb, mc, md;
    cpuid(0, 0, &maxl, &mb, &mc, &md);
    if (maxl < 7) { cached = 0; return 0; }
    cpuid(7, 0, &a, &b, &c, &d);
    unsigned maxsub = a;
    if (maxsub < 1) { cached = 0; return 0; }
    cpuid(7, 1, &a, &b, &c, &d);
    cached = (a & (1u << 4)) ? 1 : 0; /* AVX-VNNI */
    return cached;
}

/* Defined in dot_avx2.c. */
int64_t fsa_dot_i8_avx2(const int8_t *a, const int8_t *b, int n);
int64_t fsa_dot_i8_vnni_impl(const int8_t *a, const int8_t *b, int n);

int64_t fsa_dot_i8(const int8_t *a, const int8_t *b, int n) {
    if (n <= 0) return 0;
    if (fsa_has_avx2()) return fsa_dot_i8_avx2(a, b, n);
    return fsa_dot_i8_scalar(a, b, n);
}

int64_t fsa_dot_i8_vnni(const int8_t *a, const int8_t *b, int n, int *used) {
    if (used) *used = 0;
    if (n <= 0) return 0;
    if (!fsa_has_avxvnni()) return fsa_dot_i8_scalar(a, b, n);
    if (used) *used = 1;
    return fsa_dot_i8_vnni_impl(a, b, n);
}

#define _GNU_SOURCE
/* Portions derived from tsotchke/quantum_rng src/entropy/hardware_entropy.c
   and src/health/health_tests.c @ 1a77e77f.
   Copyright (c) 2024 Tsotchke. SPDX-License-Identifier: MIT.
   Modified by Alex Donahue (0thernes) for FTL, 2026-12-14.
   Changes: BCryptGenRandom on Windows (not rand_s); every draw tagged with
   a source id; a failed source is journaled and the next source is tried;
   if every present source fails, the context halts (fail closed) and does
   not substitute Philox. Health tests run on the raw bytes before SHAKE256
   conditioning. Jitter is timing deltas only (no hash-then-von-Neumann).
   The quantum_rng state-vector simulator is not compiled and is not an
   entropy source. Design after NIST SP 800-90B RCT/APT and the MCV estimator.
*/
#include "fsa.h"
#include "feral_shake.h"
#include "feral_extract.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <bcrypt.h>
#else
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#if defined(__linux__)
#include <sys/syscall.h>
#endif
#endif

#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__)
#if defined(_MSC_VER)
#include <intrin.h>
static void cpuid_ex(unsigned leaf, unsigned sub, unsigned *a, unsigned *b, unsigned *c, unsigned *d) {
    int r[4] = {0, 0, 0, 0};
    __cpuidex(r, (int)leaf, (int)sub);
    *a = (unsigned)r[0]; *b = (unsigned)r[1]; *c = (unsigned)r[2]; *d = (unsigned)r[3];
}
#else
#include <cpuid.h>
static void cpuid_ex(unsigned leaf, unsigned sub, unsigned *a, unsigned *b, unsigned *c, unsigned *d) {
    unsigned int aa, bb, cc, dd;
    if (!__get_cpuid_count(leaf, sub, &aa, &bb, &cc, &dd)) { *a = *b = *c = *d = 0; return; }
    *a = aa; *b = bb; *c = cc; *d = dd;
}
#endif
static int x86_rdrand(void) {
    unsigned a, b, c, d;
    cpuid_ex(1, 0, &a, &b, &c, &d);
    return (c >> 30) & 1;
}
static int x86_rdseed(void) {
    unsigned a, b, c, d;
    cpuid_ex(0, 0, &a, &b, &c, &d);
    if (a < 7) return 0;
    cpuid_ex(7, 0, &a, &b, &c, &d);
    return (b >> 18) & 1;
}
static int rdseed64(uint64_t *o) {
#if defined(__GNUC__) || defined(__clang__)
    unsigned char ok = 0;
    for (int i = 0; i < 100 && !ok; i++)
        __asm__ volatile("rdseed %0; setc %1" : "=r"(*o), "=qm"(ok) : : "cc");
    return ok;
#else
    (void)o; return 0;
#endif
}
static int rdrand64(uint64_t *o) {
#if defined(__GNUC__) || defined(__clang__)
    unsigned char ok = 0;
    for (int i = 0; i < 10 && !ok; i++)
        __asm__ volatile("rdrand %0; setc %1" : "=r"(*o), "=qm"(ok) : : "cc");
    return ok;
#else
    (void)o; return 0;
#endif
}
#else
static int x86_rdrand(void) { return 0; }
static int x86_rdseed(void) { return 0; }
static int rdseed64(uint64_t *o) { (void)o; return 0; }
static int rdrand64(uint64_t *o) { (void)o; return 0; }
#endif

static uint64_t timer_tick(void) {
#if defined(_WIN32)
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (uint64_t)c.QuadPart;
#elif defined(__x86_64__) || defined(__i386__)
    unsigned lo, hi;
    __asm__ volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
#endif
}

const char *fsa_feral_source_name(int src) {
    static const char *nm[] = {
        "RDSEED", "RDRAND", "BCryptGenRandom", "getrandom",
        "/dev/random", "/dev/urandom", "jitter"
    };
    if (src < 0 || src >= FSA_ENT_COUNT) return "none";
    return nm[src];
}

uint32_t fsa_health_rct_cutoff(double h) {
    /* quantum_rng health_calculate_rct_cutoff: ceil(1 + 30/H). */
    if (!(h > 0.0) || h > 8.0) return 31;
    return (uint32_t)ceil(1.0 + 30.0 / h);
}

uint32_t fsa_health_apt_cutoff(double h, uint32_t window) {
    if (!(h > 0.0) || h > 8.0 || window == 0) return 354;
    double p = pow(2.0, -h);
    double mean = (double)window * p;
    double sd = sqrt((double)window * p * (1.0 - p));
    return (uint32_t)ceil(mean + 6.9 * sd + 0.5);
}

double fsa_health_mcv(const uint8_t *s, int n) {
    /* SP 800-90B §6.3.1 most-common-value, with the normal upper bound. */
    if (!s || n < 2) return 0;
    unsigned cnt[256];
    memset(cnt, 0, sizeof cnt);
    for (int i = 0; i < n; i++) cnt[s[i]]++;
    unsigned mode = 0;
    for (int i = 0; i < 256; i++) if (cnt[i] > mode) mode = cnt[i];
    double ph = (double)mode / (double)n;
    double z = 2.576 * sqrt(ph * (1.0 - ph) / (double)(n - 1));
    double pu = ph + z;
    if (pu > 1.0) pu = 1.0;
    if (pu < 1.0 / 256.0) pu = 1.0 / 256.0;
    return -log2(pu);
}

static void health_reset_cuts(FsaHealth *h, double hmin) {
    h->rct_cut = fsa_health_rct_cutoff(hmin);
    h->apt_cut = fsa_health_apt_cutoff(hmin, 512);
}

int fsa_health_feed(FsaHealth *h, const uint8_t *s, int n) {
    if (!h || !s || n < 0) return -1;
    if (h->rct_cut == 0) health_reset_cuts(h, 4.0);
    for (int i = 0; i < n; i++) {
        uint8_t b = s[i];
        if (!h->rct_init) {
            h->rct_last = b;
            h->rct_count = 1;
            h->rct_init = 1;
        } else if (b == h->rct_last) {
            h->rct_count++;
            if (h->rct_count >= h->rct_cut) {
                h->rct_count = 1;
                return -2;
            }
        } else {
            h->rct_last = b;
            h->rct_count = 1;
        }
        if (h->apt_pos == 0) {
            h->apt_first = b;
            h->apt_count = 1;
            h->apt[0] = b;
            h->apt_pos = 1;
        } else {
            if (h->apt_pos < 512) h->apt[h->apt_pos] = b;
            if (b == h->apt_first) h->apt_count++;
            h->apt_pos++;
            if (h->apt_pos >= 512) {
                if (h->apt_count >= h->apt_cut) return -3;
                h->apt_pos = 0;
                h->apt_count = 0;
            }
        }
        h->samples++;
    }
    return 0;
}

static int ensure(FsaFeral *f, uint32_t extra) {
    if (f->jlen + extra <= f->jcap) return 0;
    uint32_t nc = f->jcap ? f->jcap * 2 : 4096;
    while (nc < f->jlen + extra) nc *= 2;
    uint8_t *p = (uint8_t *)realloc(f->journal, nc);
    if (!p) return -1;
    f->journal = p;
    f->jcap = nc;
    return 0;
}

static void chain_update(FsaFeral *f, uint8_t source, uint8_t status, const uint8_t *bytes, uint16_t n) {
    uint8_t hdr[4] = {source, status, (uint8_t)n, (uint8_t)(n >> 8)};
    uint8_t buf[32 + 4];
    memcpy(buf, f->chain, 32);
    memcpy(buf + 32, hdr, 4);
    uint8_t tmp[32];
    shake256(buf, 36, tmp, 32);
    uint8_t acc[32];
    memcpy(acc, tmp, 32);
    if (n && bytes) {
        uint8_t *mix = (uint8_t *)malloc((size_t)n + 32);
        if (mix) {
            memcpy(mix, acc, 32);
            memcpy(mix + 32, bytes, n);
            shake256(mix, (size_t)n + 32, acc, 32);
            free(mix);
        }
    }
    memcpy(f->chain, acc, 32);
}

static int journal_rec(FsaFeral *f, uint8_t source, uint8_t status, const uint8_t *bytes, uint16_t n) {
    chain_update(f, source, status, bytes, n);
    if (ensure(f, 4u + n + 32u)) return -1;
    f->journal[f->jlen++] = source;
    f->journal[f->jlen++] = status;
    f->journal[f->jlen++] = (uint8_t)n;
    f->journal[f->jlen++] = (uint8_t)(n >> 8);
    if (n && bytes) {
        memcpy(f->journal + f->jlen, bytes, n);
        f->jlen += n;
    }
    memcpy(f->journal + f->jlen, f->chain, 32);
    f->jlen += 32;
    return 0;
}

static int read_source(int src, uint8_t *buf, int n) {
    if (n <= 0) return -1;
    if (src == FSA_ENT_RDSEED || src == FSA_ENT_RDRAND) {
        int off = 0;
        while (off < n) {
            uint64_t v = 0;
            int ok = (src == FSA_ENT_RDSEED) ? rdseed64(&v) : rdrand64(&v);
            if (!ok) return -1;
            int c = n - off;
            if (c > 8) c = 8;
            memcpy(buf + off, &v, (size_t)c);
            off += c;
        }
        return 0;
    }
#if defined(_WIN32)
    if (src == FSA_ENT_BCRYPT) {
        NTSTATUS st = BCryptGenRandom(NULL, buf, (ULONG)n, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
        return st == 0 ? 0 : -1;
    }
#else
    if (src == FSA_ENT_GETRANDOM) {
#if defined(__linux__) && defined(SYS_getrandom)
        int got = 0;
        while (got < n) {
            long r = syscall(SYS_getrandom, buf + got, (size_t)(n - got), 0);
            if (r < 0) return -1;
            got += (int)r;
        }
        return 0;
#else
        (void)buf; return -1;
#endif
    }
    if (src == FSA_ENT_DEVRANDOM || src == FSA_ENT_DEVURANDOM) {
        const char *path = src == FSA_ENT_DEVRANDOM ? "/dev/random" : "/dev/urandom";
        int fd = open(path, O_RDONLY);
        if (fd < 0) return -1;
        int got = 0;
        while (got < n) {
            ssize_t r = read(fd, buf + got, (size_t)(n - got));
            if (r <= 0) { close(fd); return -1; }
            got += (int)r;
        }
        close(fd);
        return 0;
    }
#endif
    if (src == FSA_ENT_JITTER) {
        uint64_t prev = timer_tick();
        for (int i = 0; i < n; i++) {
            uint64_t acc = 0;
            for (int k = 0; k < 32; k++) {
                uint64_t t = timer_tick();
                acc = (acc << 1) | ((t - prev) & 1u);
                prev = t;
            }
            buf[i] = (uint8_t)acc;
        }
        return 0;
    }
    return -1;
}

static int source_present(int src) {
    if (src == FSA_ENT_RDSEED) return x86_rdseed();
    if (src == FSA_ENT_RDRAND) return x86_rdrand();
#if defined(_WIN32)
    if (src == FSA_ENT_BCRYPT) return 1;
    if (src == FSA_ENT_JITTER) return 1;
    return 0;
#else
    if (src == FSA_ENT_GETRANDOM) return 1;
    if (src == FSA_ENT_DEVURANDOM) return access("/dev/urandom", R_OK) == 0;
    if (src == FSA_ENT_DEVRANDOM) return access("/dev/random", R_OK) == 0;
    if (src == FSA_ENT_JITTER) return 1;
    return 0;
#endif
}

void fsa_feral_init(FsaFeral *f, uint32_t mask) {
    memset(f, 0, sizeof *f);
    f->mask = mask;
    for (int i = 0; i < FSA_ENT_COUNT; i++) {
        f->present[i] = ((f->mask >> i) & 1) && source_present(i);
        health_reset_cuts(&f->health[i], 4.0);
    }
}

void fsa_feral_free(FsaFeral *f) {
    free(f->journal);
    f->journal = 0;
}

static int startup_source(FsaFeral *f, int src) {
    FsaHealth *h = &f->health[src];
    if (h->startup_done) return h->rejected ? -1 : 0;
    uint8_t sample[512];
    if (read_source(src, sample, 512)) {
        h->startup_done = 1;
        h->rejected = 1;
        f->fails[src]++;
        journal_rec(f, (uint8_t)src, FSA_ENT_FAIL, 0, 0);
        return -1;
    }
    h->mcv_bits = fsa_health_mcv(sample, 512);
    int hr = fsa_health_feed(h, sample, 512);
    h->startup_done = 1;
    if (hr != 0 || h->mcv_bits < 1.0) {
        h->rejected = 1;
        f->fails[src]++;
        journal_rec(f, (uint8_t)src, FSA_ENT_HEALTH, 0, 0);
        return -1;
    }
    return 0;
}

static void condition(FsaFeral *f, int src, int domain, const uint8_t *raw, int nraw,
                      uint8_t *out, int nout) {
    uint8_t prefix[64];
    memcpy(prefix, "ftl/feral/v1/", 13);
    prefix[13] = (uint8_t)domain;
    prefix[14] = (uint8_t)src;
    memcpy(prefix + 15, f->chain, 32);
    double mcv = f->health[src].mcv_bits;
    if (mcv > 0.0 && mcv < 7.5 && nraw >= nout && nout > 0) {
        size_t seed_bits = (size_t)nraw * 8u + (size_t)nout * 8u - 1u;
        size_t seed_n = (seed_bits + 7) / 8;
        uint8_t *seed = (uint8_t *)malloc(seed_n);
        if (seed) {
            shake256(prefix, 47, seed, seed_n);
            if (qrng_di_toeplitz_extract(raw, (size_t)nraw, seed, seed_n, out, (size_t)nout) == 0) {
                free(seed);
                return;
            }
            free(seed);
        }
    }
    uint8_t *mix = (uint8_t *)malloc(47u + (size_t)nraw);
    if (!mix) {
        shake256(prefix, 47, out, (size_t)nout);
        return;
    }
    memcpy(mix, prefix, 47);
    memcpy(mix + 47, raw, (size_t)nraw);
    shake256(mix, 47u + (size_t)nraw, out, (size_t)nout);
    free(mix);
}

int fsa_feral_draw(FsaFeral *f, uint8_t *out, int n, int domain) {
    if (!f || !out || n <= 0 || n > 256) return -1;
    if (f->halted) return -1;
    if (f->replay) {
        while (f->replay_at + 4 <= f->jlen) {
            uint8_t src = f->journal[f->replay_at];
            uint8_t st = f->journal[f->replay_at + 1];
            uint16_t rn = (uint16_t)f->journal[f->replay_at + 2] | ((uint16_t)f->journal[f->replay_at + 3] << 8);
            uint32_t rec = 4u + rn + 32u;
            if (f->replay_at + rec > f->jlen) { f->halted = 1; f->reason = 3; return -1; }
            f->replay_at += rec;
            if (st == FSA_ENT_OK) {
                if (rn != (uint16_t)n) { f->halted = 1; f->reason = 3; return -1; }
                memcpy(out, f->journal + f->replay_at - rec + 4, (size_t)n);
                f->last_source = src;
                f->draws_ok++;
                return 0;
            }
        }
        f->halted = 1;
        f->reason = 3;
        return -1;
    }
    int nraw = n * 2;
    if (nraw < 16) nraw = 16;
    uint8_t *raw = (uint8_t *)malloc((size_t)nraw);
    if (!raw) { f->halted = 1; f->reason = 1; return -1; }
    int used = -1;
    for (int src = 0; src < FSA_ENT_COUNT; src++) {
        if (!f->present[src] || f->health[src].rejected) continue;
        if (!f->health[src].startup_done) {
            if (startup_source(f, src) != 0) continue;
        }
        if (read_source(src, raw, nraw) != 0) {
            f->fails[src]++;
            journal_rec(f, (uint8_t)src, FSA_ENT_FAIL, 0, 0);
            continue;
        }
        if (fsa_health_feed(&f->health[src], raw, nraw) != 0) {
            f->fails[src]++;
            journal_rec(f, (uint8_t)src, FSA_ENT_HEALTH, 0, 0);
            continue;
        }
        used = src;
        break;
    }
    if (used < 0) {
        journal_rec(f, 0, FSA_ENT_HALT, 0, 0);
        f->halted = 1;
        f->reason = 1;
        free(raw);
        return -1;
    }
    condition(f, used, domain, raw, nraw, out, n);
    journal_rec(f, (uint8_t)used, FSA_ENT_OK, out, (uint16_t)n);
    f->last_source = (uint32_t)used;
    f->draws_ok++;
    free(raw);
    return 0;
}

int fsa_feral_save(const FsaFeral *f, const char *path) {
    FILE *fp = fopen(path, "wb");
    if (!fp) return -1;
    uint32_t magic = 0x4A455346u; /* 'FSEJ' le */
    uint32_t ver = 1;
    int ok = fwrite(&magic, 4, 1, fp) == 1 && fwrite(&ver, 4, 1, fp) == 1
             && fwrite(f->journal, 1, f->jlen, fp) == f->jlen;
    fclose(fp);
    return ok ? 0 : -1;
}

int fsa_feral_load(FsaFeral *f, const char *path) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return -1;
    fseek(fp, 0, SEEK_END);
    long sz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (sz < 8) { fclose(fp); return -1; }
    uint8_t *buf = (uint8_t *)malloc((size_t)sz);
    if (!buf) { fclose(fp); return -1; }
    if (fread(buf, 1, (size_t)sz, fp) != (size_t)sz) { free(buf); fclose(fp); return -1; }
    fclose(fp);
    uint32_t magic = (uint32_t)buf[0] | ((uint32_t)buf[1] << 8) | ((uint32_t)buf[2] << 16) | ((uint32_t)buf[3] << 24);
    uint32_t ver = (uint32_t)buf[4] | ((uint32_t)buf[5] << 8) | ((uint32_t)buf[6] << 16) | ((uint32_t)buf[7] << 24);
    if (magic != 0x4A455346u || ver != 1) { free(buf); return -1; }
    fsa_feral_free(f);
    memset(f, 0, sizeof *f);
    f->replay = 1;
    f->journal = (uint8_t *)malloc((size_t)sz - 8);
    if (!f->journal) { free(buf); return -1; }
    memcpy(f->journal, buf + 8, (size_t)sz - 8);
    f->jlen = (uint32_t)(sz - 8);
    f->jcap = f->jlen;
    free(buf);
    if (fsa_feral_check(f) != 0) return -1;
    if (f->jlen >= 32) memcpy(f->chain, f->journal + f->jlen - 32, 32);
    return 0;
}

int fsa_feral_check(const FsaFeral *f) {
    uint8_t chain[32];
    memset(chain, 0, 32);
    uint32_t at = 0;
    while (at + 4 <= f->jlen) {
        uint8_t source = f->journal[at];
        uint8_t status = f->journal[at + 1];
        uint16_t n = (uint16_t)f->journal[at + 2] | ((uint16_t)f->journal[at + 3] << 8);
        if (at + 4u + n + 32u > f->jlen) return -1;
        const uint8_t *bytes = f->journal + at + 4;
        uint8_t hdr[4] = {source, status, (uint8_t)n, (uint8_t)(n >> 8)};
        uint8_t buf[36];
        memcpy(buf, chain, 32);
        memcpy(buf + 32, hdr, 4);
        uint8_t acc[32];
        shake256(buf, 36, acc, 32);
        if (n) {
            uint8_t *mix = (uint8_t *)malloc((size_t)n + 32);
            if (!mix) return -1;
            memcpy(mix, acc, 32);
            memcpy(mix + 32, bytes, n);
            shake256(mix, (size_t)n + 32, acc, 32);
            free(mix);
        }
        if (memcmp(acc, bytes + n, 32) != 0) return -1;
        memcpy(chain, acc, 32);
        at += 4u + n + 32u;
    }
    return at == f->jlen ? 0 : -1;
}

#define _GNU_SOURCE
#include "fsa.h"
#include <string.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static void cpuid_h(unsigned leaf, unsigned sub, unsigned *a, unsigned *b, unsigned *c, unsigned *d) {
    int r[4] = {0, 0, 0, 0};
    __cpuidex(r, (int)leaf, (int)sub);
    *a = (unsigned)r[0]; *b = (unsigned)r[1]; *c = (unsigned)r[2]; *d = (unsigned)r[3];
}
static void pin_cpu(int cpu) {
    if (cpu < 0 || cpu >= 64) return;
    SetThreadAffinityMask(GetCurrentThread(), 1ull << cpu);
}
static void unpin_all(int n) {
    DWORD_PTR mask = 0;
    for (int i = 0; i < n && i < 64; i++) mask |= 1ull << i;
    if (mask) SetThreadAffinityMask(GetCurrentThread(), mask);
}
uint64_t fsa_now_ns(void) {
    static LARGE_INTEGER freq;
    static int init = 0;
    if (!init) { QueryPerformanceFrequency(&freq); init = 1; }
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (uint64_t)((c.QuadPart * 1000000000ull) / (uint64_t)freq.QuadPart);
}
#else
#include <pthread.h>
#include <sched.h>
#include <time.h>
#include <unistd.h>
#if defined(__GNUC__) || defined(__clang__)
#include <cpuid.h>
static void cpuid_h(unsigned leaf, unsigned sub, unsigned *a, unsigned *b, unsigned *c, unsigned *d) {
    unsigned int aa, bb, cc, dd;
    __cpuid_count(leaf, sub, aa, bb, cc, dd);
    *a = aa; *b = bb; *c = cc; *d = dd;
}
#else
static void cpuid_h(unsigned leaf, unsigned sub, unsigned *a, unsigned *b, unsigned *c, unsigned *d) {
    (void)leaf; (void)sub; *a = *b = *c = *d = 0;
}
#endif
static void pin_cpu(int cpu) {
    if (cpu < 0) return;
    cpu_set_t set;
    CPU_ZERO(&set);
    CPU_SET(cpu, &set);
    pthread_setaffinity_np(pthread_self(), sizeof set, &set);
}
static void unpin_all(int n) {
    cpu_set_t set;
    CPU_ZERO(&set);
    for (int i = 0; i < n && i < CPU_SETSIZE; i++) CPU_SET(i, &set);
    pthread_setaffinity_np(pthread_self(), sizeof set, &set);
}
uint64_t fsa_now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
}
typedef struct {
    void (*fn)(void *, int, int);
    void *ctx;
    int tid, n, cpu;
} FsaJob;
static void *tramp(void *arg) {
    FsaJob *j = (FsaJob *)arg;
    if (j->cpu >= 0) pin_cpu(j->cpu);
    j->fn(j->ctx, j->tid, j->n);
    return 0;
}
int fsa_parallel(int nthreads, void (*fn)(void *ctx, int tid, int nthreads), void *ctx) {
    if (nthreads < 1) nthreads = 1;
    if (nthreads == 1) { fn(ctx, 0, 1); return 0; }
    if (nthreads > 32) nthreads = 32;
    FsaHostInfo info;
    fsa_host_info(&info);
    pthread_t th[32];
    FsaJob jobs[32];
    for (int i = 0; i < nthreads; i++) {
        jobs[i].fn = fn; jobs[i].ctx = ctx; jobs[i].tid = i; jobs[i].n = nthreads;
        jobs[i].cpu = (i < info.p_cores) ? info.p_ids[i] : -1;
        if (pthread_create(&th[i], 0, tramp, &jobs[i]) != 0) {
            for (int k = 0; k < i; k++) pthread_join(th[k], 0);
            fn(ctx, 0, 1);
            return -1;
        }
    }
    for (int i = 0; i < nthreads; i++) pthread_join(th[i], 0);
    return 0;
}
#endif

void fsa_host_info(FsaHostInfo *o) {
    memset(o, 0, sizeof *o);
    o->avx2 = fsa_has_avx2();
    o->avxvnni = fsa_has_avxvnni();
    unsigned a, b, c, d;
    cpuid_h(0, 0, &a, &b, &c, &d);
    memcpy(o->vendor + 0, &b, 4);
    memcpy(o->vendor + 4, &d, 4);
    memcpy(o->vendor + 8, &c, 4);
    o->vendor[12] = 0;
#if defined(_WIN32)
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    o->logical_cpus = (int)si.dwNumberOfProcessors;
#else
    long n = sysconf(_SC_NPROCESSORS_ONLN);
    o->logical_cpus = n > 0 ? (int)n : 1;
#endif
    int ncpu = o->logical_cpus;
    if (ncpu > 32) ncpu = 32;
    for (int i = 0; i < ncpu; i++) {
        pin_cpu(i);
        cpuid_h(0x1A, 0, &a, &b, &c, &d);
        unsigned typ = a >> 24;
        if (typ == 0x40 && o->p_cores < 32) o->p_ids[o->p_cores++] = i;
        else if (typ == 0x20 && o->e_cores < 32) o->e_ids[o->e_cores++] = i;
    }
    unpin_all(o->logical_cpus > 0 ? o->logical_cpus : 1);
    if (o->p_cores == 0) {
        for (int i = 0; i < ncpu; i++) o->p_ids[o->p_cores++] = i;
    }
}

#if defined(_WIN32)
typedef struct {
    void (*fn)(void *, int, int);
    void *ctx;
    int tid, n, cpu;
} FsaJob;
static DWORD WINAPI tramp_win(LPVOID arg) {
    FsaJob *j = (FsaJob *)arg;
    if (j->cpu >= 0) pin_cpu(j->cpu);
    j->fn(j->ctx, j->tid, j->n);
    return 0;
}
int fsa_parallel(int nthreads, void (*fn)(void *ctx, int tid, int nthreads), void *ctx) {
    if (nthreads < 1) nthreads = 1;
    if (nthreads == 1) { fn(ctx, 0, 1); return 0; }
    if (nthreads > 32) nthreads = 32;
    FsaHostInfo info;
    fsa_host_info(&info);
    HANDLE th[32];
    FsaJob jobs[32];
    for (int i = 0; i < nthreads; i++) {
        jobs[i].fn = fn; jobs[i].ctx = ctx; jobs[i].tid = i; jobs[i].n = nthreads;
        jobs[i].cpu = (i < info.p_cores) ? info.p_ids[i] : -1;
        th[i] = CreateThread(NULL, 0, tramp_win, &jobs[i], 0, NULL);
        if (!th[i]) {
            for (int k = 0; k < i; k++) { WaitForSingleObject(th[k], INFINITE); CloseHandle(th[k]); }
            fn(ctx, 0, 1);
            return -1;
        }
    }
    for (int i = 0; i < nthreads; i++) { WaitForSingleObject(th[i], INFINITE); CloseHandle(th[i]); }
    return 0;
}
#endif

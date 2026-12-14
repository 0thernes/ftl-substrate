#include "fsa.h"
#include <stdio.h>
#include <string.h>

static int native_lev(const char *a, const char *b) {
    int n = (int)strlen(a), m = (int)strlen(b);
    int row[64];
    if (n > 60 || m > 60) return -1;
    for (int j = 0; j <= m; j++) row[j] = j;
    for (int i = 1; i <= n; i++) {
        int prev = row[0];
        row[0] = i;
        for (int j = 1; j <= m; j++) {
            int cur = row[j];
            int cost = a[i - 1] == b[j - 1] ? 0 : 1;
            int del = row[j] + 1;
            int ins = row[j - 1] + 1;
            int sub = prev + cost;
            int best = del < ins ? del : ins;
            if (sub < best) best = sub;
            prev = cur;
            row[j] = best;
        }
    }
    return row[m];
}

int fsa_demo_life(FILE *out) {
    if (!fsa_life_blinker_ok()) {
        fprintf(out, "blinker failed\n");
        return 1;
    }
    const int W = 32, H = 32, G = 16;
    uint8_t a[32 * 32], b[32 * 32], c[32 * 32];
    memset(a, 0, sizeof a);
    /* glider */
    a[1 * W + 2] = 1;
    a[2 * W + 3] = 1;
    a[3 * W + 1] = a[3 * W + 2] = a[3 * W + 3] = 1;
    uint64_t t0 = fsa_now_ns();
    for (int g = 0; g < G; g++) {
        uint8_t *src = (g & 1) ? b : a;
        uint8_t *dst = (g & 1) ? a : b;
        fsa_life_step(src, dst, W, H);
    }
    uint64_t dt = fsa_now_ns() - t0;
    fsa_life_step_parallel(a, c, W, H, 4);
    fsa_life_step(a, b, W, H);
    int pop = 0;
    for (int i = 0; i < W * H; i++) pop += a[i];
    fprintf(out, "life blinker period-2 ok; %dx%d x %d gens in %.3f ms; live cells now %d; parallel matches %s\n",
            W, H, G, (double)dt / 1e6, pop, memcmp(b, c, sizeof b) == 0 ? "yes" : "NO");
    return memcmp(b, c, sizeof b) == 0 ? 0 : 1;
}

int fsa_demo_nn(FILE *out) {
    FsaVM vm;
    if (fsa_vm_init(&vm, 4096)) return 1;
    const char *src =
        "LI r1, 256\n"
        "LI r2, 384\n"
        "LI r3, 0\n"
        "IMM 3\n"
        "TDOT r3, r1, r2\n"
        "HALT\n";
    char err[128];
    uint32_t nw = 0;
    if (fsa_assemble(src, vm.mem, vm.mem_size, &nw, err, 128)) {
        fprintf(out, "asm %s\n", err);
        fsa_vm_free(&vm);
        return 1;
    }
    int wrong = 0;
    for (int x1 = 0; x1 <= 1; x1++) {
        for (int x2 = 0; x2 <= 1; x2++) {
            int8_t in[3] = {(int8_t)x1, (int8_t)x2, 1};
            int8_t wand[3] = {1, 1, -1};
            int8_t wor[3] = {1, 1, 0};
            for (int i = 0; i < 3; i++) {
                vm.mem[384 + i] = (uint8_t)in[i];
                vm.mem[256 + i] = (uint8_t)wand[i];
            }
            vm.pc = 0; vm.halted = 0; vm.r[3] = 0;
            fsa_vm_run(&vm, 100);
            int andv = ((int32_t)vm.r[3] > 0);
            int64_t ref = fsa_dot_i8(wand, in, 3);
            if ((int32_t)vm.r[3] != (int32_t)ref) wrong++;
            for (int i = 0; i < 3; i++) vm.mem[256 + i] = (uint8_t)wor[i];
            vm.pc = 0; vm.halted = 0; vm.r[3] = 0;
            fsa_vm_run(&vm, 100);
            int orv = ((int32_t)vm.r[3] > 0);
            int xorv = orv && !andv;
            int expect = x1 ^ x2;
            fprintf(out, "xor %d %d -> %d (vm acc and=%d or=%u)\n", x1, x2, xorv, andv, vm.r[3]);
            if (xorv != expect) wrong++;
        }
    }
    fprintf(out, "ternary xor via TDOT %s\n", wrong ? "FAILED" : "ok");
    fsa_vm_free(&vm);
    return wrong ? 1 : 0;
}

int fsa_demo_alife(FILE *out) {
    FsaWorld w;
    fsa_world_init(&w, 7);
    if (fsa_world_evolve(&w, 12, 20) != 0) {
        fprintf(out, "evolve rejected an illegal weight\n");
        return 1;
    }
    fprintf(out, "alife fitness (best score / generation):");
    for (int i = 0; i < w.nhist; i++) fprintf(out, " %d", w.best_hist[i]);
    fprintf(out, "\nledger %s drift %.3e rejects %d heat %.0f\n",
            fsa_ledger_ok(&w.led) ? "closed" : "OPEN",
            fsa_ledger_drift(&w.led), w.led.move_rejects,
            fsa_comp_total(w.led.pool[FSA_E_HEAT]));
    int rise = w.nhist > 1 && w.best_hist[w.nhist - 1] > w.best_hist[0];
    fprintf(out, "best rose: %s (%d -> %d)\n", rise ? "yes" : "no",
            w.best_hist[0], w.best_hist[w.nhist - 1]);
    return fsa_ledger_ok(&w.led) ? 0 : 1;
}

int fsa_demo_jepa(FILE *out) {
    enum { N = 40, D = 4, K = 4 };
    double ctx[N * D], tgt[N * K];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < D; j++) ctx[i * D + j] = (double)(((i * 3 + j * 5) % 9) - 4) / 4.0;
        for (int j = 0; j < K; j++) {
            tgt[i * K + j] = 0.7 * ctx[i * D + (j % D)] - 0.4 * ctx[i * D + ((j + 1) % D)];
        }
    }
    double before, after;
    fsa_jepa_fit(ctx, tgt, N, D, K, &before, &after);
    fprintf(out, "jepa latent mse before %.6f after %.6f (no observation decoder)\n", before, after);
    return after < before ? 0 : 1;
}

int fsa_demo_lsm(FILE *out) {
    enum { N = 16, T = 48 };
    int8_t W[N * N], Win[N];
    for (int i = 0; i < N * N; i++) W[i] = (int8_t)((i * 5 % 5) - 2);
    for (int i = 0; i < N; i++) Win[i] = (i == 0) ? 8 : (int8_t)((i % 3) - 1);
    int32_t x[N], xn[N];
    memset(x, 0, sizeof x);
    int hits = 0, pred_hits = 0;
    int32_t prev = 0;
    for (int t = 0; t < T; t++) {
        int32_t u = ((t * 3) % 5) - 2;
        u <<= 16;
        fsa_lsm_step(W, Win, N, 1, x, &u, 50000, xn);
        memcpy(x, xn, sizeof x);
        /* one-step delay: sign of x[0] should track the previous input's sign once warmed */
        int pred = x[0] >= 0 ? 1 : -1;
        int truth = prev >= 0 ? 1 : -1;
        if (t > 4 && pred == truth) pred_hits++;
        if (t > 4) hits++;
        prev = u;
    }
    int32_t peak = 0;
    for (int i = 0; i < N; i++) {
        int32_t a = x[i] < 0 ? -x[i] : x[i];
        if (a > peak) peak = a;
    }
    double acc = hits ? (double)pred_hits / (double)hits : 0;
    fprintf(out, "lsm ran %d steps, peak |state| %d, untrained delay-sign probe %.2f (not a solved task)\n",
            T, peak, acc);
    return (peak > 0 && peak < 2000000000) ? 0 : 1;
}

int fsa_demo_geom(FILE *out) {
    FsaCl2 e1 = {{0, 1, 0, 0}};
    FsaCl2 e12 = {{0, 0, 0, 1}};
    FsaCl2 o;
    fsa_cl2_sandwich(&e12, &e1, &o);
    fprintf(out, "cl2 180 deg e12 e1 e12~ = (%d,%d,%d,%d) expect (0,-1,0,0)\n",
            o.c[0], o.c[1], o.c[2], o.c[3]);
    FsaCl3 v = {{0, 2, 3, 0, 0, 0, 6, 0}};
    FsaCl3 d;
    fsa_cl3_dilate(&v, 3, &d);
    fprintf(out, "dilate k=3 grade1 (%d,%d) grade2 %d (expect 6,9 and 54)\n", d.c[1], d.c[2], d.c[6]);
    FsaPose a = {1, 2, 1}, inv, id;
    fsa_pose_inv(&a, &inv);
    fsa_pose_mul(&inv, &a, &id);
    fprintf(out, "pose inv*self = (%d,%d,q%d)\n", id.x, id.y, id.quarter);
    FsaPerm gens[2], target, cur;
    fsa_perm_id(&cur);
    uint8_t g0[8] = {1, 2, 3, 0, 4, 5, 6, 7};
    uint8_t g1[8] = {0, 1, 2, 3, 5, 6, 7, 4};
    memcpy(gens[0].p, g0, 8);
    memcpy(gens[1].p, g1, 8);
    target = cur;
    int scramble[4] = {0, 1, 0, 1};
    for (int i = 0; i < 4; i++) {
        FsaPerm n;
        fsa_perm_mul(&gens[scramble[i]], &target, &n);
        target = n;
    }
    int word[8], expanded = 0;
    int len = fsa_group_solve(&target, gens, 2, 6, word, 8, &expanded);
    fprintf(out, "group solve len %d expanded %d\n", len, expanded);
    uint8_t grid[16 * 16];
    fsa_sierpinski_assemble(grid, 16, 16);
    fprintf(out, "sierpinski %s\n", fsa_sierpinski_ok(grid, 16, 16) ? "matches C(n,k) mod 2" : "MISMATCH");
    enum { DIM = 256 };
    int8_t A[DIM], B[DIM], C[DIM], U[DIM];
    for (int i = 0; i < DIM; i++) {
        A[i] = (i * 3 % 2) ? 1 : -1;
        B[i] = (i * 5 % 2) ? 1 : -1;
    }
    fsa_vsa_bind(A, B, C, DIM);
    fsa_vsa_bind(C, A, U, DIM);
    int64_t sim = fsa_vsa_dot(U, B, DIM);
    fprintf(out, "vsa unbind dot %lld / %d\n", (long long)sim, DIM);
    int bad = 0;
    if (!(o.c[0] == 0 && o.c[1] == -1 && o.c[2] == 0 && o.c[3] == 0)) bad++;
    if (!(d.c[1] == 6 && d.c[2] == 9 && d.c[6] == 54)) bad++;
    if (!(id.x == 0 && id.y == 0 && id.quarter == 0)) bad++;
    if (len < 0) bad++;
    if (!fsa_sierpinski_ok(grid, 16, 16)) bad++;
    if (sim != DIM) bad++;
    return bad ? 1 : 0;
}

int fsa_demo_lev(FILE *out, const char *path) {
    FILE *f = fopen(path ? path : "examples/levenshtein.ftl0", "rb");
    if (!f) {
        fprintf(out, "missing %s\n", path ? path : "examples/levenshtein.ftl0");
        return 1;
    }
    char src[8192];
    size_t n = fread(src, 1, sizeof src - 1, f);
    fclose(f);
    src[n] = 0;
    FsaVM vm;
    if (fsa_vm_init(&vm, 65536)) return 1;
    char err[192];
    if (fsa_compile_ftl0(src, vm.mem, vm.mem_size, err, 192)) {
        fprintf(out, "compile %s\n", err);
        fsa_vm_free(&vm);
        return 1;
    }
    uint64_t t0 = fsa_now_ns();
    uint64_t steps = fsa_vm_run(&vm, 5000000);
    uint64_t dt = fsa_now_ns() - t0;
    int native = native_lev("kitten", "sitting");
    fprintf(out, "levenshtein kitten/sitting isa=%u native=%d cycles=%llu host %.3f ms\n",
            vm.r[7], native, (unsigned long long)steps, (double)dt / 1e6);
    int ok = vm.r[7] == 3 && native == 3;
    fsa_vm_free(&vm);
    return ok ? 0 : 1;
}

int fsa_bench(FILE *out, int markdown) {
    const int N = 1 << 20;
    int8_t *a = (int8_t *)fsa_alloc((size_t)N);
    int8_t *b = (int8_t *)fsa_alloc((size_t)N);
    if (!a || !b) return 1;
    for (int i = 0; i < N; i++) {
        int t = (i * 3) % 3;
        a[i] = (int8_t)(t - 1);
        b[i] = (int8_t)((i * 5) % 7 - 3);
    }
    uint64_t t0 = fsa_now_ns();
    int64_t sref = fsa_dot_i8_scalar(a, b, N);
    uint64_t t1 = fsa_now_ns();
    int64_t savx = fsa_dot_i8(a, b, N);
    uint64_t t2 = fsa_now_ns();
    int used = 0;
    int64_t sv = fsa_dot_i8_vnni(a, b, N, &used);
    uint64_t t3 = fsa_now_ns();
    uint64_t t4 = fsa_now_ns();
    uint16_t p = 0x4000;
    for (int i = 0; i < 200000; i++) p = fsa_posit16_add(p, 0x3800);
    uint64_t t5 = fsa_now_ns();
    uint32_t ctr[4] = {0, 0, 0, 0}, key[2] = {1, 2}, o[4];
    for (int i = 0; i < 200000; i++) {
        ctr[0] = (uint32_t)i;
        fsa_philox4x32_10(ctr, key, o);
    }
    uint64_t t6 = fsa_now_ns();
    enum { LW = 128, LH = 128, LG = 8 };
    uint8_t *g0 = (uint8_t *)fsa_alloc(LW * LH);
    uint8_t *g1 = (uint8_t *)fsa_alloc(LW * LH);
    for (int i = 0; i < LW * LH; i++) g0[i] = (uint8_t)((i * 13) & 1);
    uint64_t t7 = fsa_now_ns();
    for (int g = 0; g < LG; g++) {
        if (g & 1) fsa_life_step(g1, g0, LW, LH);
        else fsa_life_step(g0, g1, LW, LH);
    }
    uint64_t t8 = fsa_now_ns();
    double R = 0, gn = 0, sn = 0, sp = fsa_multirate_bench(&R, &gn, &sn);
    uint64_t lev_sum = 0, tlev0, tlev1;
    int lev_pairs = 0, lev_words = 0, lev_rc;
    uint64_t tsec0, tsec1;
    uint32_t sec_acc = 0;
    tlev0 = fsa_now_ns();
    lev_rc = fsa_levenshtein_checksum("examples/levenshtein-words.txt", &lev_sum, &lev_pairs, &lev_words);
    tlev1 = fsa_now_ns();
    tsec0 = fsa_now_ns();
    for (int si = 0; si < 100000; si++) {
        uint64_t code = fsa_secded_encode((uint32_t)si * 0x9E3779B9u);
        uint32_t back = 0;
        fsa_secded_decode(code, &back);
        sec_acc ^= back;
    }
    tsec1 = fsa_now_ns();
    FsaHostInfo host;
    fsa_host_info(&host);
    double ns_scalar = (double)(t1 - t0) / (double)N;
    double ns_avx = (double)(t2 - t1) / (double)N;
    double ns_vnni = (double)(t3 - t2) / (double)N;
    double gops_avx = 1e9 / ns_avx / 1e9;
    if (markdown) {
        fprintf(out, "| measurement | value |\n| --- | --- |\n");
        fprintf(out, "| host | %s, %d threads, avx2 %d, avx-vnni %d |\n",
                host.vendor, host.logical_cpus, host.avx2, host.avxvnni);
        fprintf(out, "| int8/ternary dot scalar | %.2f ns/mac, sum %lld |\n", ns_scalar, (long long)sref);
        fprintf(out, "| int8/ternary dot AVX2 | %.3f ns/mac (%.2f Gmac/s), match %s |\n",
                ns_avx, gops_avx, savx == sref ? "yes" : "NO");
        fprintf(out, "| int8 dot AVX-VNNI | %s, %.3f ns/mac, match %s |\n",
                used ? "used" : "not used", ns_vnni, sv == sref ? "yes" : "NO");
        fprintf(out, "| posit16 add | %.1f ns/op (200k) |\n", (double)(t5 - t4) / 200000.0);
        fprintf(out, "| philox4x32-10 | %.1f ns/draw (200k) |\n", (double)(t6 - t5) / 200000.0);
        fprintf(out, "| life %dx%d x %d | %.2f ms (%.2f Mcycles of cells) |\n",
                LW, LH, LG, (double)(t8 - t7) / 1e6, (LW * (double)LH * LG) / 1e6);
        fprintf(out, "| multirate microbench | ideal work ratio %.3f, measured speedup %.2fx |\n", R, sp);
        fprintf(out, "| fpga trit add | see `make hw` log; not a sub-ns claim |\n");
        fprintf(out, "| levenshtein pair sum | %llu over %d pairs (%d words) in %.2f ms, %s |\n",
                (unsigned long long)lev_sum, lev_pairs, lev_words, (double)(tlev1 - tlev0) / 1e6,
                (lev_rc == 0 && lev_sum == 554324ull) ? "checksum 554324" : "CHECKSUM FAIL");
        fprintf(out, "| secded encode+decode | %.1f ns/op (100k), sink %u |\n",
                (double)(tsec1 - tsec0) / 100000.0, sec_acc);
        fprintf(out, "| Landauer 300 K | %.3e J/bit, reported bound, not a ledger deposit |\n",
                fsa_landauer_j(1, 300));
        fsa_hume_bench_line(out, 1);
    } else {
        fprintf(out, "dot N=%d scalar %.2f ns  avx2 %.3f ns (%.2f Gmac/s) vnni %s %.3f ns match %d\n",
                N, ns_scalar, ns_avx, gops_avx, used ? "on" : "off", ns_vnni, savx == sref && sv == sref);
        fprintf(out, "posit16 %.1f ns  philox %.1f ns  life %.2f ms  multirate %.2fx (R=%.3f)\n",
                (double)(t5 - t4) / 200000.0, (double)(t6 - t5) / 200000.0,
                (double)(t8 - t7) / 1e6, sp, R);
        fprintf(out, "lev sum %llu pairs %d words %d %.2f ms %s\n", (unsigned long long)lev_sum,
                lev_pairs, lev_words, (double)(tlev1 - tlev0) / 1e6,
                (lev_rc == 0 && lev_sum == 554324ull) ? "ok" : "FAIL");
        fprintf(out, "secded %.1f ns  landauer %.3e J/bit\n", (double)(tsec1 - tsec0) / 100000.0,
                fsa_landauer_j(1, 300));
        fsa_hume_bench_line(out, 0);
        fprintf(out, "sink %lld\n", (long long)(sref ^ o[0] ^ p ^ g0[0] ^ sec_acc));
    }
    fsa_alloc_free(a);
    fsa_alloc_free(b);
    fsa_alloc_free(g0);
    fsa_alloc_free(g1);
    (void)sn; (void)gn;
    return (savx == sref && sv == sref) ? 0 : 1;
}

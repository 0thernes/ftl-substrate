#include "fsa.h"
#include <stdio.h>
#include <string.h>

static int fails;
static void check(int cond, const char *msg, int line) {
    if (!cond) {
        fprintf(stderr, "FAIL %s:%d %s\n", "tests/test_all.c", line, msg);
        fails++;
    }
}
#define CHECK(c) check((c), #c, __LINE__)

static const char *LEV =
    "data a = [107, 105, 116, 116, 101, 110]\n"
    "data b = [115, 105, 116, 116, 105, 110, 103]\n"
    "fn main() {\n"
    "  let n = 6\n let m = 7\n let w = 8\n let i = 0\n"
    "  while i < n + 1 { st(2000 + i * w, i) i = i + 1 }\n"
    "  let j = 0\n while j < m + 1 { st(2000 + j, j) j = j + 1 }\n"
    "  i = 1\n while i < n + 1 {\n"
    "    j = 1\n while j < m + 1 {\n"
    "      let ca = ld(a + i - 1)\n let cb = ld(b + j - 1)\n let cost = 1\n"
    "      if ca == cb { cost = 0 }\n"
    "      let del = ld(2000 + (i - 1) * w + j) + 1\n"
    "      let ins = ld(2000 + i * w + (j - 1)) + 1\n"
    "      let sub = ld(2000 + (i - 1) * w + (j - 1)) + cost\n"
    "      let best = del\n if ins < best { best = ins }\n if sub < best { best = sub }\n"
    "      st(2000 + i * w + j, best)\n j = j + 1\n"
    "    }\n i = i + 1\n"
    "  }\n return ld(2000 + n * w + m)\n }\n";

int main(void) {
    uint8_t dig[32];
    char hex[65];
    fsa_sha256("abc", 3, dig);
    fsa_sha256_hex(dig, hex);
    CHECK(strcmp(hex, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") == 0);

    uint32_t ctr[4] = {0, 0, 0, 0}, key[2] = {0, 0}, out[4];
    fsa_philox4x32_10(ctr, key, out);
    CHECK(out[0] == 0x6627e8d5u && out[1] == 0xe169c58du && out[2] == 0xbc57ac4cu && out[3] == 0x9b00dbd8u);
    uint32_t c1[4] = {0xffffffffu, 0xffffffffu, 0xffffffffu, 0xffffffffu};
    uint32_t k1[2] = {0xffffffffu, 0xffffffffu};
    fsa_philox4x32_10(c1, k1, out);
    CHECK(out[0] == 0x408f276du && out[3] == 0x6d5451fdu);
    uint32_t a0[4], a1[4];
    fsa_philox_draw(42, FSA_DOM_WORLD, 1, 0, 7, FSA_PUR_DRAW, 0, a0);
    fsa_philox_draw(42, FSA_DOM_WORLD, 1, 0, 7, FSA_PUR_DRAW, 0, a1);
    CHECK(memcmp(a0, a1, 16) == 0);
    fsa_philox_draw(42, FSA_DOM_WORLD, 1, 0, 7, FSA_PUR_DRAW, 3, a1);
    CHECK(memcmp(a0, a1, 16) != 0);
    uint32_t world[4], ent[4], world2[4];
    fsa_philox_draw(9, FSA_DOM_WORLD, 1, 0, 1, FSA_PUR_DRAW, 0, world);
    fsa_philox_draw(9, FSA_DOM_ENTITY, 1, 2, 1, FSA_PUR_DRAW, 5, ent);
    fsa_philox_draw(9, FSA_DOM_WORLD, 1, 0, 1, FSA_PUR_DRAW, 0, world2);
    CHECK(memcmp(world, world2, 16) == 0);
    (void)ent;
    CHECK(fsa_seed_class(150) == FSA_SEED_PRACTICE);
    CHECK(fsa_seed_class(2500) == FSA_SEED_TUNING);
    CHECK(fsa_seed_class(5001) == FSA_SEED_LOCKED);

    int bad = 0;
    for (int i = 0; i < 65536; i++) {
        if (i == 0x8000) continue;
        int64_t m; int e;
        if (fsa_posit16_decode((uint16_t)i, &m, &e)) { bad++; continue; }
        if (fsa_posit16_from_dyadic(m, e) != (uint16_t)i) bad++;
    }
    CHECK(bad == 0);
    CHECK(fsa_posit16_add(0x4000, 0x4000) == 0x5000);
    CHECK(fsa_posit16_mul(0x5000, 0x5000) == 0x6000);
    CHECK(fsa_posit16_add(0x4000, 0xC000) == 0);
    CHECK(fsa_posit16_add(0x8000, 0x4000) == 0x8000);

    uint8_t r[4], s[4], o[4];
    for (int x = 0; x < FSA_RNS_M; x += 13) {
        fsa_rns_from_int(x, r);
        CHECK(fsa_rns_to_int(r) == x);
    }
    fsa_rns_from_int(20, r);
    fsa_rns_from_int(31, s);
    fsa_rns_add(r, s, o);
    CHECK(fsa_rns_to_int(o) == 51);
    fsa_rns_mul(r, s, o);
    CHECK(fsa_rns_to_int(o) == (20 * 31) % FSA_RNS_M);
    CHECK(fsa_trit9_from_u(fsa_trit9_to_u(-40)) == -40);
    CHECK(fsa_trit9_from_u(fsa_trit9_to_u(100)) == 100);
    int tr[5] = {1, 0, -1, 1, -1}, ur[5];
    fsa_unpack5(fsa_pack5(tr), ur);
    CHECK(ur[0] == 1 && ur[2] == -1 && ur[4] == -1);

    int wts[32];
    for (int i = 0; i < 32; i++) wts[i] = (i % 3) - 1;
    uint8_t blk[19];
    fsa_tern_block_pack(blk, wts, 0x0100, 9, 4, 2, 0x11, 0x22);
    int w2[32]; int16_t sc; uint16_t col, row, delay; int okc = 0;
    fsa_tern_block_unpack(blk, w2, &sc, &col, &row, &delay, &okc);
    CHECK(okc && sc == 0x0100 && col == 9 && row == 4);
    for (int i = 0; i < 32; i++) CHECK(w2[i] == wts[i]);
    int i4[32];
    for (int i = 0; i < 32; i++) i4[i] = (i % 16) - 8;
    uint8_t b4[28], masks[8] = {1, 2, 3, 4, 5, 6, 7, 8}, masks2[8];
    uint16_t sc16 = fsa_f64_to_fp16(1.5), tile = 0;
    fsa_int4_block_pack(b4, i4, sc16, 7, masks);
    int i4b[32];
    fsa_int4_block_unpack(b4, i4b, &sc16, &tile, masks2);
    CHECK(tile == 7 && sc16 == fsa_f64_to_fp16(1.5));
    for (int i = 0; i < 32; i++) CHECK(i4b[i] == i4[i]);
    CHECK(fsa_fp16_to_f64(fsa_f64_to_fp16(-2.0)) == -2.0);
    CHECK(fsa_bf16_to_f64(fsa_f64_to_bf16(1.0)) == 1.0);
    float big = 100000.0f, tiny = 1.0e-6f;
    CHECK(big + tiny == big);

    double pools[11] = {100, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    FsaLedger L;
    fsa_ledger_init(&L, pools);
    CHECK(fsa_ledger_move(&L, 0, 4, 30) == 0);
    CHECK(fsa_ledger_ok(&L));
    CHECK(fsa_ledger_move(&L, FSA_E_HEAT, FSA_E_ATP, 1) != 0);
    CHECK(L.second_law_faults > 0);
    CHECK(fsa_q_bytes(10, &okc) == 16384 && okc);
    CHECK(fsa_q_bytes(32, &okc) == 0 && !okc);
    CHECK(fsa_q_bytes(-1, &okc) == 0);
    CHECK(fsa_exp_det(0.0) == 1.0);

    int8_t A[300], B[300];
    for (int i = 0; i < 300; i++) { A[i] = (int8_t)((i % 3) - 1); B[i] = (int8_t)((i % 5) - 2); }
    int64_t ds = fsa_dot_i8_scalar(A, B, 300);
    int64_t dv = fsa_dot_i8(A, B, 300);
    int used = 0;
    int64_t dn = fsa_dot_i8_vnni(A, B, 300, &used);
    CHECK(ds == dv && ds == dn);

    char text[80], err[128];
    int rtbad = 0;
    for (int i = 0; i < 65536; i++) {
        uint8_t one[2] = {(uint8_t)i, (uint8_t)(i >> 8)};
        uint8_t back[4];
        uint32_t nw = 0;
        fsa_disassemble(one, 1, text, 80);
        if (fsa_assemble(text, back, 4, &nw, err, 128) || nw != 1 || back[0] != one[0] || back[1] != one[1])
            rtbad++;
    }
    CHECK(rtbad == 0);

    FsaVM vm;
    CHECK(fsa_vm_init(&vm, 65536) == 0);
    const char *count =
        "LI r6, 0\nLI r0, 0\nLI r1, 10\nloop:\nLI r2, 1\nADD r0, r0, r2\n"
        "CMP r3, r0, r1\nBZ done\nBRA loop\ndone:\nMOV r7, r0, r0\nHALT\n";
    uint32_t nw = 0;
    CHECK(fsa_assemble(count, vm.mem, vm.mem_size, &nw, err, 128) == 0);
    fsa_vm_run(&vm, 10000);
    CHECK(vm.halted && vm.r[7] == 10);
    /* closure: flip bits, still runs */
    vm.mem[4] ^= 0xA5;
    vm.pc = 0; vm.halted = 0;
    fsa_vm_run(&vm, 200);
    CHECK(1);

    fsa_vm_reset(&vm);
    CHECK(fsa_compile_ftl0(LEV, vm.mem, vm.mem_size, err, 128) == 0);
    fsa_vm_run(&vm, 5000000);
    CHECK(vm.r[7] == 3);

    uint8_t h1[32], h2[32];
    uint16_t words[4] = {1, 2, 3, 4};
    fsa_block_hash(words, 4, h1);
    words[2] ^= 1;
    fsa_block_hash(words, 4, h2);
    CHECK(memcmp(h1, h2, 32) != 0);

    CHECK(fsa_life_blinker_ok());
    CHECK(fsa_demo_nn(stdout) == 0);
    CHECK(fsa_demo_geom(stdout) == 0);
    CHECK(fsa_demo_jepa(stdout) == 0);

    int intact, lesion;
    fsa_fasting_demo(&intact, &lesion);
    CHECK(intact * 10 >= lesion * 16);
    double me, oe;
    fsa_antithetic_demo(&me, &oe);
    CHECK(me < 0.01 && me < oe);
    CHECK(fsa_ttc_forage(4, 6, 10) == 1);
    CHECK(fsa_audit_leaky(1.0, -2e-11) == 1);
    CHECK(fsa_audit_leaky(1.0, -1e-5) == 1);
    CHECK(fsa_audit_leaky(1.0, 0) == 0);
    CHECK(fsa_audit_cosmetic(0) == 1 && fsa_audit_cosmetic(1) == 0);
    CHECK(fsa_audit_oracle_source("FOOD_X") == 1);
    CHECK(fsa_audit_frozen(1, 1, 0) == 1);
    int shuf[2] = {1, 0}, ident[2] = {0, 1};
    CHECK(fsa_audit_shuffled(shuf, 2) == 1 && fsa_audit_shuffled(ident, 2) == 0);
    double pv[3] = {0.01, 0.04, 0.03}, adj[3];
    fsa_holm(pv, 3, adj);
    CHECK(adj[0] > 0.029 && adj[0] < 0.031 && adj[1] > 0.059 && adj[1] < 0.061);

    FsaWorld w;
    fsa_world_init(&w, 7);
    uint64_t allocs = fsa_alloc_count;
    for (int i = 0; i < 200; i++) fsa_world_tick(&w);
    CHECK(fsa_alloc_count == allocs);
    CHECK(fsa_ledger_ok(&w.led));
    fsa_world_hash(&w, h1);
    w.ui_open = 1;
    w.ui_frames += 10;
    fsa_world_hash(&w, h2);
    CHECK(memcmp(h1, h2, 32) == 0);
    uint8_t snap[16384];
    int sn = fsa_world_snapshot(&w, snap, 16384);
    CHECK(sn > 0);
    FsaWorld wb;
    fsa_world_fork(&w, &wb);
    CHECK(fsa_world_restore(&wb, snap, sn) == 0);
    for (int i = 0; i < 30; i++) { fsa_world_tick(&w); fsa_world_tick(&wb); }
    fsa_world_hash(&w, h1);
    fsa_world_hash(&wb, h2);
    CHECK(memcmp(h1, h2, 32) == 0);
    FsaWorld we;
    fsa_world_init(&we, 7);
    CHECK(fsa_world_evolve(&we, 12, 20) == 0);
    CHECK(we.best_hist[we.nhist - 1] > we.best_hist[0]);
    CHECK(fsa_ledger_ok(&we.led));
    CHECK(fsa_seed_retire(&w, 5001) == 0);
    CHECK(!fsa_seed_allowed(&w, 5001));
    CHECK(fsa_seed_allowed(&w, 150));

    FsaIval iv = fsa_ival_mul(fsa_ival(-1, 2), fsa_ival(3, 4));
    CHECK(iv.lo <= -4 && iv.hi >= 8);
    int kw[4] = {0, 1, 2, 3};
    double kx[4] = {0.1, 0.9, 0.2, 0.8};
    fsa_kwta(kx, 4, 2);
    CHECK(kx[0] == 0 && kx[2] == 0 && kx[1] != 0 && kx[3] != 0);
    (void)kw;

    CHECK(fsa_dcaap_xor(0, 0) == 0 && fsa_dcaap_xor(1, 0) == 1 && fsa_dcaap_xor(1, 1) == 0 && fsa_dcaap_xor(0, 1) == 1);
    FsaLif lif = {0, 0};
    int spiked = 0;
    for (int i = 0; i < 20; i++) spiked += fsa_lif_step(&lif, 20000, 60000, 50000);
    CHECK(spiked > 0);
    int32_t st = 0;
    st = fsa_scan_step(st, 1 << 15, 1 << 16, 2 << 16);
    CHECK(st != 0);
    double cfc = 0;
    for (int i = 0; i < 10; i++) cfc = fsa_cfc_step(cfc, 0.4, 1, 1, 0.5, 0.1);
    CHECK(cfc < 1.1 && cfc > -1.1);

    uint32_t edges[64];
    int ne = fsa_watts_strogatz(8, 2, 0, 1, edges);
    CHECK(ne == 8);

    CHECK(fsa_atlas_selftest(stderr) == 0);
    CHECK(fsa_hume_selftest(stderr) == 0);
    CHECK(fsa_soft_selftest(stderr) == 0);
    CHECK(fsa_assay_selftest(stderr) == 0);
    CHECK(fsa_hume2_selftest(stderr) == 0);
    CHECK(fsa_harvest_selftest(stderr) == 0);
    CHECK(fsa_atlasgap_selftest(stderr) == 0);
    CHECK(fsa_lineage_selftest(stderr) == 0);
    CHECK(fsa_climb_selftest(stderr) == 0);
    CHECK(fsa_climb_more_selftest(stderr) == 0);
    CHECK(fsa_oevo_selftest(stderr) == 0);
    CHECK(fsa_hume_rnn_selftest(stderr) == 0);
    {
        double div = 0;
        uint32_t novel = 0;
        int pop = 0;
        CHECK(fsa_soup_span(11, 400, 1, &div, &novel, &pop, 0, 0) == 0);
        CHECK(div > 0.01);
        CHECK(pop >= 2);
        CHECK(novel >= 2);
    }

    printf("tests failed: %d\n", fails);
    fsa_vm_free(&vm);
    return fails ? 1 : 0;
}

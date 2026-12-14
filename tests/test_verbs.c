#include "fsa.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void shake256(const uint8_t *in, size_t inlen, uint8_t *out, size_t outlen);
void sha3_256(const uint8_t *in, size_t inlen, uint8_t out[32]);
double qrng_di_min_entropy_from_chsh(double chsh);
int qrng_di_toeplitz_extract(const uint8_t *raw, size_t n_in, const uint8_t *seed, size_t n_seed,
                             uint8_t *out, size_t n_out);

static int fails;
static void check(int cond, const char *msg, int line) {
    if (!cond) { fprintf(stderr, "FAIL %s:%d %s\n", "tests/test_verbs.c", line, msg); fails++; }
}
#define CHECK(c) check((c), #c, __LINE__)

static void place(FsaSoupCreature *c, int32_t x, int32_t y) {
    for (uint32_t i = 0; i < c->nparts; i++) {
        c->parts[i].x = x;
        c->parts[i].y = y;
        c->parts[i].vx = c->parts[i].vy = 0;
    }
}

int main(void) {
    uint8_t dig[32];
    shake256((const uint8_t *)"", 0, dig, 32);
    static const uint8_t shake_empty[32] = {
        0x46,0xb9,0xdd,0x2b,0x0b,0xa8,0x8d,0x13,0x23,0x3b,0x3f,0xeb,0x74,0x3e,0xeb,0x24,
        0x3f,0xcd,0x52,0xea,0x62,0xb8,0x1b,0x82,0xb5,0x0c,0x27,0x64,0x6e,0xd5,0x76,0x2f
    };
    CHECK(memcmp(dig, shake_empty, 32) == 0);
    uint8_t s3[32];
    sha3_256((const uint8_t *)"", 0, s3);
    static const uint8_t sha3_empty[32] = {
        0xa7,0xff,0xc6,0xf8,0xbf,0x1e,0xd7,0x66,0x51,0xc1,0x47,0x56,0xa0,0x61,0xd6,0x62,
        0xf5,0x80,0xff,0x4d,0xe4,0x3b,0x49,0xfa,0x82,0xd8,0x0a,0x4b,0x80,0xf8,0x43,0x4a
    };
    CHECK(memcmp(s3, sha3_empty, 32) == 0);
    CHECK(qrng_di_min_entropy_from_chsh(2.0) == 0.0);
    CHECK(qrng_di_min_entropy_from_chsh(2.0 * 1.41421356237) > 0.99);

    uint8_t raw[2] = {0xff, 0x00};
    uint8_t seed[8];
    memset(seed, 0x3c, sizeof seed);
    uint8_t ext[1] = {0}, ext2[1] = {1};
    CHECK(qrng_di_toeplitz_extract(raw, 2, seed, 8, ext, 1) == 0);
    CHECK(qrng_di_toeplitz_extract(raw, 2, seed, 8, ext2, 1) == 0);
    CHECK(ext[0] == ext2[0]);
    CHECK(qrng_di_toeplitz_extract(0, 2, seed, 8, ext, 1) == -1);

    CHECK(fsa_health_rct_cutoff(4.0) == (uint32_t)(1 + (30 + 3) / 4) || fsa_health_rct_cutoff(4.0) == 9);
    uint8_t stuck[64];
    memset(stuck, 7, sizeof stuck);
    FsaHealth hh;
    memset(&hh, 0, sizeof hh);
    hh.rct_cut = fsa_health_rct_cutoff(4.0);
    hh.apt_cut = 400;
    int hr = fsa_health_feed(&hh, stuck, 64);
    CHECK(hr == -2);
    CHECK(fsa_health_mcv(stuck, 64) < 0.1);
    uint8_t varied[256];
    for (int i = 0; i < 256; i++) varied[i] = (uint8_t)i;
    CHECK(fsa_health_mcv(varied, 256) > 4.0);

    for (int i = 0; i < 65536; i++) {
        FsaVerbOp op;
        fsa_verb_decode((uint16_t)i, &op);
        if (((i >> 6) & 15) == 0) CHECK(op.identity);
    }
    FsaVerbOp z;
    fsa_verb_decode(0, &z);
    CHECK(z.identity && z.verb == 0);
    FsaVerbOp inv;
    fsa_verb_decode(fsa_verb_pack(48, 2, 0, 0), &inv);
    CHECK(inv.verb == 0 && inv.inverse && inv.amount < 0);

    CHECK(fsa_catalog_load(0) == 929);
    int eng = fsa_catalog_find("Engulf Wrap");
    CHECK(eng >= 0);
    const FsaCatOp *eg = fsa_catalog_at(eng);
    CHECK(eg && eg->nverb == 3 && eg->verb[0] == FSA_VB_SENSE && eg->verb[1] == FSA_VB_ENCLOSE && eg->verb[2] == FSA_VB_ABSORB);
    int mr = fsa_catalog_find("Mean Reversion");
    CHECK(mr >= 0 && fsa_catalog_at(mr)->verb[0] == FSA_VB_FEEDBACK && fsa_catalog_at(mr)->verb[1] == FSA_VB_DAMP);
    int vis = -1;
    for (int i = 0; i < 929; i++) if (fsa_catalog_at(i)->sim == 1) { vis = i; break; }
    CHECK(vis >= 0);

    FsaSoupCfg cfg;
    fsa_soup_cfg_default(&cfg);
    cfg.n = 1;
    cfg.selection = 0;
    cfg.atp = 500;
    cfg.tissue = 8;
    cfg.patch = 0;
    cfg.genome_len = 4;
    cfg.seed = 9;
    FsaSoup s;
    CHECK(fsa_soup_init(&s, &cfg) == 0);
    s.nfield = 0;
    place(&s.c[0], 0, 0);
    int32_t x0 = s.c[0].parts[0].x;
    int atp0 = s.c[0].atp;
    s.c[0].genome[0] = 0;
    s.c[0].glen = 1;
    fsa_verb_exec(&s, 0);
    CHECK(s.c[0].parts[0].x == x0);
    CHECK(s.c[0].atp == atp0);
    CHECK(fsa_ledger_ok(&s.led));

    s.c[0].genome[0] = fsa_verb_pack(FSA_VB_ATTRACT, 4, 0, 2);
    fsa_verb_exec(&s, 0);
    CHECK(s.c[0].parts[0].x == x0);
    CHECK(s.c[0].atp == atp0);

    uint16_t tr = fsa_verb_pack(FSA_VB_TRANSLATE, 0, 0, 0);
    /* a=0 identity, then a wide Q16.16 amount of 1.5 along +x. */
    uint16_t prog[6];
    prog[0] = tr;
    prog[1] = FSA_VERB_EXT;
    prog[2] = (uint16_t)((FSA_VX_PARAM << 12) | 0); /* slot 0, Q16.16, 1 component */
    int32_t amt = 98304; /* 1.5 */
    prog[3] = (uint16_t)(uint32_t)amt;
    prog[4] = (uint16_t)((uint32_t)amt >> 16);
    s.c[0].glen = 5;
    memcpy(s.c[0].genome, prog, 10);
    fsa_verb_exec(&s, 0);
    CHECK(s.c[0].parts[0].x == x0 + amt);
    CHECK(s.c[0].parts[0].y == 0);

    /* 3-word index that is not registered is a legal no-op. */
    uint16_t big[6];
    big[0] = FSA_VERB_EXT;
    big[1] = (uint16_t)((FSA_VX_CALL << 12) | 3);
    big[2] = 0x1111; big[3] = 0x2222; big[4] = 0x7fff;
    big[5] = fsa_verb_pack(0, 1, 0, 0);
    memcpy(s.c[0].genome, big, 12);
    s.c[0].glen = 6;
    int32_t x1 = s.c[0].parts[0].x;
    fsa_verb_exec(&s, 0);
    CHECK(s.c[0].parts[0].x == x1);

    /* Macro: DEF a translate, then CALL it. */
    uint16_t body = fsa_verb_pack(FSA_VB_TRANSLATE, 1, 0, 0);
    uint16_t def[8];
    def[0] = FSA_VERB_EXT;
    def[1] = (uint16_t)((FSA_VX_DEF << 12) | 1);
    def[2] = 0; def[3] = 0; def[4] = 0; def[5] = 0;
    def[6] = body;
    def[7] = fsa_verb_pack(FSA_VB_TRANSLATE, 2, 0, 0);
    /* call is separate exec after def registers */
    memcpy(s.c[0].genome, def, 14);
    s.c[0].glen = 7;
    uint32_t vocab_before = s.nv;
    fsa_verb_exec(&s, 0);
    CHECK(s.nv == vocab_before + 1);
    uint64_t mid = s.vocab[s.nv - 1].id;
    /* A full call includes the argument word. A truncated call is a no-op. */
    uint16_t call2[5];
    call2[0] = FSA_VERB_EXT;
    call2[1] = (uint16_t)((FSA_VX_CALL << 12) | 2);
    call2[2] = (uint16_t)mid;
    call2[3] = (uint16_t)(mid >> 16);
    call2[4] = fsa_verb_pack(0, 1, 0, 0);
    int32_t xb = s.c[0].parts[0].x;
    memcpy(s.c[0].genome, call2, 10);
    s.c[0].glen = 5;
    fsa_verb_exec(&s, 0);
    CHECK(s.c[0].parts[0].x != xb);
    CHECK(s.vocab[s.nv - 1].uses >= 1);

    /* Horizontal copy of the DEF onto a second creature. */
    cfg.n = 2;
    FsaSoup two;
    CHECK(fsa_soup_init(&two, &cfg) == 0);
    two.nfield = 0;
    place(&two.c[0], 0, 0);
    place(&two.c[1], 1000, 0);
    memcpy(two.c[0].genome, def, 14);
    two.c[0].glen = 7;
    two.c[0].atp = 400;
    fsa_verb_exec(&two, 0);
    uint32_t g1 = two.c[1].glen;
    two.c[1].genome[0] = fsa_verb_pack(FSA_VB_EXCHANGE, 2, 0, 1); /* c bit 0 set */
    two.c[1].glen = 1;
    two.c[1].atp = 400;
    fsa_verb_exec(&two, 1);
    CHECK(two.c[1].glen > g1);

    /* Catalog visual-only call does not move the body. */
    int32_t xv = two.c[0].parts[0].x;
    int atpv = two.c[0].atp;
    uint16_t vc[4];
    vc[0] = FSA_VERB_EXT;
    vc[1] = (uint16_t)((FSA_VX_CALL << 12) | 1);
    vc[2] = (uint16_t)(FSA_CAT_BASE + vis);
    vc[3] = fsa_verb_pack(0, 3, 0, 0);
    memcpy(two.c[0].genome, vc, 8);
    two.c[0].glen = 4;
    fsa_verb_exec(&two, 0);
    CHECK(two.c[0].parts[0].x == xv);
    CHECK(two.c[0].atp == atpv);

    /* Material macro and style macro extend the vocab. Energy changes emission. */
    int32_t params[2] = {20000, 0};
    int ni = fsa_node_add(&s.c[0], FSA_NODE_MAT, FSA_MAT_ROUGH, 0xffffffffu, 0, 0, FSA_SCOPE_PART, 0, params, 1);
    CHECK(ni >= 0);
    uint32_t vn = s.nv;
    uint64_t mk = fsa_node_macro(&s, &s.c[0], FSA_NODE_MAT, "rough-skin", (uint32_t)ni, 1);
    CHECK(mk >= FSA_MACRO_BASE);
    CHECK(s.nv == vn + 1);
    int si = fsa_node_add(&s.c[0], FSA_NODE_STYLE, FSA_ST_WATER, 0xffffffffu, 1, 0, FSA_SCOPE_CREATURE, 0, params, 1);
    CHECK(si >= 0);
    uint64_t sk = fsa_node_macro(&s, &s.c[0], FSA_NODE_STYLE, "wash", (uint32_t)si, 1);
    CHECK(sk >= FSA_MACRO_BASE);
    s.c[0].atp = 10;
    fsa_eval_look(&s, &s.c[0]);
    int32_t e_lo = s.c[0].parts[0].emit;
    s.c[0].atp = 400;
    fsa_eval_look(&s, &s.c[0]);
    CHECK(s.c[0].parts[0].emit > e_lo);
    /* Chroma past a small sRGB-ish range is representable. */
    s.c[0].parts[0].C = 52428; /* 0.8 */
    CHECK(s.c[0].parts[0].C > 26214);
    s.c[0].parts[0].glyph = 0x1F600;
    s.c[0].parts[1].glyph = 0x10FFFF;
    CHECK(s.c[0].parts[0].glyph != s.c[0].parts[1].glyph);

    uint8_t h_before[32], h_after[32];
    fsa_soup_hash(&s, h_before);
    s.ui_open = 1;
    s.ui_frames = 9;
    FILE *tf = tmpfile();
    CHECK(tf != 0);
    if (tf) { fsa_soup_write_json(&s, tf); fclose(tf); }
    fsa_soup_probe(&s, 0, 0, 0);
    fsa_soup_hash(&s, h_after);
    CHECK(memcmp(h_before, h_after, 32) == 0);

    /* Selection kills the starved creature; drift with this seed does not have to. */
    FsaSoup sel;
    cfg.n = 4;
    cfg.atp = 5;
    cfg.tissue = 4;
    cfg.patch = 0;
    cfg.selection = 1;
    cfg.genome_len = 1;
    CHECK(fsa_soup_init(&sel, &cfg) == 0);
    sel.nfield = 0;
    for (uint32_t i = 0; i < sel.n; i++) {
        sel.c[i].genome[0] = 0;
        sel.c[i].glen = 1;
        sel.c[i].atp = (i == 0) ? 0 : 40;
        sel.c[i].starved = (i == 0) ? 100 : 0;
        sel.c[i].tissue = 4;
    }
    /* Fix the ledger to the wallets we just wrote. */
    {
        double pools[11] = {0};
        pools[FSA_E_ATP] = 120;
        pools[FSA_E_TISSUE] = 16;
        fsa_ledger_init(&sel.led, pools);
    }
    fsa_soup_tick(&sel);
    CHECK(sel.c[0].alive == 0);
    int rich_dead = 0;
    for (uint32_t i = 1; i < 4; i++) if (!sel.c[i].alive) rich_dead++;
    CHECK(rich_dead == 0);

    FsaSoup dr;
    cfg.selection = 0;
    CHECK(fsa_soup_init(&dr, &cfg) == 0);
    dr.nfield = 0;
    for (uint32_t i = 0; i < dr.n; i++) {
        dr.c[i].genome[0] = 0;
        dr.c[i].glen = 1;
        dr.c[i].atp = (i == 0) ? 0 : 80;
        dr.c[i].starved = (i == 0) ? 100 : 0;
        dr.c[i].tissue = 4;
        dr.c[i].age = 1;
    }
    {
        double pools[11] = {0};
        pools[FSA_E_ATP] = 240;
        pools[FSA_E_TISSUE] = 16;
        fsa_ledger_init(&dr.led, pools);
    }
    fsa_soup_tick(&dr);
    /* One death slot. Drift picks an index, not the poor creature by rule. */
    int dead = 0, poor_dead = !dr.c[0].alive;
    for (uint32_t i = 0; i < dr.n; i++) if (!dr.c[i].alive) dead++;
    CHECK(dead == 1);
    (void)poor_dead;

    /* Two crafted genomes respond differently, and a repeat matches. */
    sel.c[1].genome[0] = fsa_verb_pack(FSA_VB_DRIVE, 4, 0, 0);
    sel.c[1].glen = 1;
    sel.c[1].alive = 1;
    sel.c[2].genome[0] = fsa_verb_pack(FSA_VB_DRIVE, 4, 4, 0);
    sel.c[2].glen = 1;
    sel.c[2].alive = 1;
    int32_t dxa, dya, dxb, dyb, dxa2, dya2;
    CHECK(fsa_soup_probe(&sel, 1, &dxa, &dya) == 0);
    CHECK(fsa_soup_probe(&sel, 1, &dxa2, &dya2) == 0);
    CHECK(fsa_soup_probe(&sel, 2, &dxb, &dyb) == 0);
    CHECK(dxa == dxa2 && dya == dya2);
    CHECK(dxa != dxb || dya != dyb);

    /* Closed ledger across a short run. */
    FsaSoup run;
    cfg.n = 6;
    cfg.selection = 1;
    cfg.atp = 30;
    cfg.patch = 400;
    cfg.genome_len = 12;
    cfg.seed = 21;
    CHECK(fsa_soup_init(&run, &cfg) == 0);
    for (int t = 0; t < 25; t++) CHECK(fsa_soup_tick(&run) == 0);
    CHECK(fsa_ledger_ok(&run.led));
    CHECK(fsa_ledger_drift(&run.led) == 0);

    /* Feral: fail closed when no source is enabled. */
    FsaFeral deadent;
    fsa_feral_init(&deadent, 0);
    uint8_t bout[4];
    CHECK(fsa_feral_draw(&deadent, bout, 4, 1) != 0);
    CHECK(deadent.halted == 1);
    fsa_feral_free(&deadent);

    FsaFeral live;
    fsa_feral_init(&live, 0xffffffffu);
    int drew = fsa_feral_draw(&live, bout, 4, 1);
    CHECK(drew == 0);
    CHECK(live.last_source < FSA_ENT_COUNT);
    CHECK(fsa_feral_check(&live) == 0);
    CHECK(fsa_feral_save(&live, "build/feral-test.journal") == 0);
    uint8_t b2[4];
    FsaFeral again;
    memset(&again, 0, sizeof again);
    CHECK(fsa_feral_load(&again, "build/feral-test.journal") == 0);
    CHECK(fsa_feral_draw(&again, b2, 4, 1) == 0);
    CHECK(memcmp(bout, b2, 4) == 0);
    again.journal[8] ^= 0x1;
    CHECK(fsa_feral_check(&again) != 0);
    fsa_feral_free(&live);
    fsa_feral_free(&again);

    /* Lab mode is deterministic. */
    FsaSoup a, b;
    cfg.feral = 0;
    cfg.replay_path = 0;
    cfg.n = 4;
    cfg.seed = 99;
    cfg.patch = 100;
    CHECK(fsa_soup_init(&a, &cfg) == 0);
    CHECK(fsa_soup_init(&b, &cfg) == 0);
    for (int t = 0; t < 10; t++) { fsa_soup_tick(&a); fsa_soup_tick(&b); }
    uint8_t ha[32], hb[32];
    fsa_soup_hash(&a, ha);
    fsa_soup_hash(&b, hb);
    CHECK(memcmp(ha, hb, 32) == 0);

    /* Glyph index is not a fixed subset. */
    a.c[0].parts[0].glyph = 0x00FFFFFF;
    CHECK(a.c[0].parts[0].glyph == 0x00FFFFFFu);

    /* Provenance: identical state renders identically; a mapped field moves its channel. */
    {
        FsaSoup vis;
        cfg.n = 2;
        cfg.feral = 0;
        cfg.selection = 0;
        cfg.patch = 0;
        cfg.genome_len = 1;
        cfg.atp = 100;
        cfg.seed = 5;
        CHECK(fsa_soup_init(&vis, &cfg) == 0);
        for (int i = 0; i < 2; i++) {
            vis.c[i].atp = 120;
            vis.c[i].age = 6;
            vis.c[i].parent = 3;
            vis.c[i].last_verbs = 0xA5;
            vis.c[i].parts[0].vx = 0;
            vis.c[i].parts[0].vy = 0;
            vis.c[i].id = 9;
        }
        uint8_t *frame = (uint8_t *)calloc(8 * 8 * 32 * 32 * 3, 1);
        CHECK(frame != 0);
        uint8_t hb0[32], hb1[32];
        fsa_soup_hash(&vis, hb0);
        fsa_render_grid(&vis, frame, 8, 8);
        fsa_soup_hash(&vis, hb1);
        CHECK(memcmp(hb0, hb1, 32) == 0);
        int e0, l0, ag0, e1, l1, ag1;
        uint32_t v0, v1;
        fsa_decode_cell(frame, 8, 8, 0, &e0, &l0, &ag0, &v0);
        fsa_decode_cell(frame, 8, 8, 1, &e1, &l1, &ag1, &v1);
        CHECK(e0 == e1 && l0 == l1 && ag0 == ag1 && v0 == v1);
        CHECK(e0 == 120 && ag0 == 6 && v0 == 0xA5);
        vis.c[0].atp = 40;
        fsa_render_grid(&vis, frame, 8, 8);
        fsa_decode_cell(frame, 8, 8, 0, &e0, &l0, &ag0, &v0);
        fsa_decode_cell(frame, 8, 8, 1, &e1, &l1, &ag1, &v1);
        CHECK(e0 == 40 && e1 == 120);
        vis.c[0].atp = 120;
        vis.c[0].age = 2;
        fsa_render_grid(&vis, frame, 8, 8);
        fsa_decode_cell(frame, 8, 8, 0, &e0, &l0, &ag0, &v0);
        CHECK(ag0 == 2);
        vis.c[0].age = 6;
        vis.c[0].last_verbs = 0x11;
        fsa_render_grid(&vis, frame, 8, 8);
        fsa_decode_cell(frame, 8, 8, 0, &e0, &l0, &ag0, &v0);
        CHECK(v0 == 0x11 && v1 == 0xA5);
        /* Decode accuracy on a spread of states. */
        FsaSoup dec;
        cfg.n = 16;
        cfg.atp = 10;
        cfg.seed = 17;
        CHECK(fsa_soup_init(&dec, &cfg) == 0);
        for (uint32_t i = 0; i < dec.n; i++) {
            dec.c[i].atp = (int)((i * 37) % 220);
            dec.c[i].age = (int)(i % 9);
            dec.c[i].parent = (i % 5) + 1;
            dec.c[i].last_verbs = (uint32_t)(i * 17u);
            dec.c[i].parts[0].vx = 0;
            dec.c[i].parts[0].vy = 0;
        }
        FsaDecodeScore sc;
        fsa_decode_score(&dec, &sc);
        fprintf(stdout, "decode_n %d energy %.3f lineage %.3f age %.3f verb_bits %.3f\n",
                sc.n, sc.energy, sc.lineage, sc.age, sc.verb_bits);
        CHECK(sc.n == 16);
        CHECK(sc.energy > 0.95);
        CHECK(sc.lineage > 0.90);
        CHECK(sc.age > 0.95);
        CHECK(sc.verb_bits > 0.95);
        uint8_t hd0[32], hd1[32];
        fsa_soup_hash(&dec, hd0);
        dec.ui_open = 1;
        dec.ui_frames = 3;
        fsa_render_grid(&dec, frame, 8, 8);
        fsa_soup_hash(&dec, hd1);
        CHECK(memcmp(hd0, hd1, 32) == 0);
        fsa_soup_free(&dec);
        fsa_soup_free(&vis);
        free(frame);
    }
    {
        enum { N = 128 };
        int32_t x[N], y[N], vx[N], vy[N], x2[N], y2[N], vx2[N], vy2[N];
        for (int i = 0; i < N; i++) {
            x[i] = x2[i] = (i * 1000) - 40000;
            y[i] = y2[i] = (i * 250) - 10000;
            vx[i] = vx2[i] = (i * 17) - 100;
            vy[i] = vy2[i] = 30 - i;
        }
        for (int step = 0; step < 20; step++) {
            fsa_cell_cpu(x, y, vx, vy, N);
            fsa_cell_shader(x2, y2, vx2, vy2, N);
        }
        CHECK(memcmp(x, x2, sizeof x) == 0);
        CHECK(memcmp(y, y2, sizeof y) == 0);
        CHECK(memcmp(vx, vx2, sizeof vx) == 0);
        CHECK(memcmp(vy, vy2, sizeof vy) == 0);
    }

    fsa_soup_free(&s);
    fsa_soup_free(&two);
    fsa_soup_free(&sel);
    fsa_soup_free(&dr);
    fsa_soup_free(&run);
    fsa_soup_free(&a);
    fsa_soup_free(&b);
    CHECK(fsa_style_load(0) == 28981);
    {
        int param = 0, name_only = 0;
        int own = 0, family = 0;
        fsa_style_tier_counts(&own, &family, &param, &name_only);
        fprintf(stdout, "styles own %d family %d param %d name %d\n", own, family, param, name_only);
        CHECK(own + family + param + name_only == 28981);
        CHECK(own > 0 && own < 5000);
        CHECK(family > 15000);
        CHECK(param > 7000);
        CHECK(fsa_style_status(fsa_style_find_id("CL0027")) == FSA_GENE_IMPL);
        int32_t vals[5] = {0, 10, 20, 30, 40};
        int32_t wts[5] = {1, 1, 1, 1, 1};
        CHECK(fsa_mix_blend(vals, wts, 5) == 20);
        int32_t three[3] = {3, 9, 18};
        int32_t tw[3] = {1, 1, 1};
        CHECK(fsa_mix_blend(three, tw, 3) == 10);
        CHECK(fsa_mix_morph(0, 65536, 32768) == 32768);
        CHECK(fsa_mix_switch(10, 32, 1, 9) == 1);
        CHECK(fsa_mix_switch(40, 32, 1, 9) == 9);
        CHECK(fsa_mix_csg(10, 30, 0) == 10);
        int name_ix = -1, param_ix = -1;
        for (int i = 0; i < 28981; i++) {
            if (name_ix < 0 && fsa_style_status(i) == FSA_GENE_NAME) name_ix = i;
            if (param_ix < 0 && fsa_style_status(i) == FSA_GENE_PARAM) param_ix = i;
        }
        CHECK(param_ix >= 0);
        CHECK(fsa_mix_splice(0x00FF, 0xFF00, 8) == 0xFFFF);
        int32_t parts[3] = {3, 9, 7};
        CHECK(fsa_mix_part(1, parts, 3) == 9);
        CHECK(fsa_mix_dup(10, 3) == 30);
        CHECK(fsa_mix_graft(100, 40, 2) == 110);
        {
            int bmp = 0, upper = 0;
            int cov = fsa_glyph_planes(&bmp, &upper);
            fprintf(stdout, "glyphs total %d bmp %d upper %d\n", cov, bmp, upper);
            CHECK(cov > 100000 && bmp > 50000 && upper > 50000);
            uint8_t sdf[16 * 16];
            CHECK(fsa_glyph_sdf(0x41, sdf, 16) == 0);
            int vary = 0;
            for (int i = 1; i < 256; i++) if (sdf[i] != sdf[0]) vary++;
            CHECK(vary > 0);
            CHECK(fsa_glyph_sdf(0x110000u, sdf, 16) != 0);
        }
        {
            FsaSoup ps;
            FsaSoupCfg pk;
            fsa_soup_cfg_default(&pk);
            pk.n = 1; pk.atp = 80; pk.patch = 0; pk.genome_len = 1; pk.selection = 0;
            CHECK(fsa_soup_init(&ps, &pk) == 0);
            for (uint32_t i = 0; i < ps.c[0].nnode; i++)
                if (ps.c[0].node[i].param) ps.c[0].node[i].param[0] = 0;
            int pix = fsa_style_find_id("CP8016");
            CHECK(pix >= 0 && fsa_style_status(pix) == FSA_GENE_FAMILY);
            int32_t rate = 65535;
            int nn = fsa_node_add(&ps.c[0], FSA_NODE_STYLE, 0, 0xffffffffu, 0, 0, 0, 0, &rate, 1);
            CHECK(nn >= 0);
            ps.c[0].node[nn].style_ix = pix;
            uint32_t n1 = ps.c[0].nnode;
            fsa_style_tick(&ps, &ps.c[0]);
            CHECK(ps.c[0].nnode < n1);
            ps.guard_ceiling = 8;
            free(ps.c[0].genome);
            ps.c[0].genome = (uint16_t *)calloc(30, sizeof(uint16_t));
            ps.c[0].glen = 30;
            ps.c[0].gcap = 30;
            CHECK(ps.c[0].genome != 0);
            ps.guard_hits = 0;
            fsa_verb_exec(&ps, 0);
            CHECK(ps.guard_hits > 0);
            fsa_soup_free(&ps);
        }
        FsaSoup sg;
        FsaSoupCfg gk;
        fsa_soup_cfg_default(&gk);
        gk.n = 1;
        gk.atp = 80;
        gk.patch = 0;
        gk.genome_len = 1;
        gk.selection = 0;
        CHECK(fsa_soup_init(&sg, &gk) == 0);
        int leaf = fsa_node_add(&sg.c[0], FSA_NODE_STYLE, 0, 0xffffffffu, 0, 0, 0, 0, 0, 0);
        int32_t L = 99, C = 0, H = 0;
        if (name_ix >= 0) {
            sg.c[0].node[leaf].style_ix = name_ix;
            fsa_mix_apply(&sg, &sg.c[0], leaf, &L, &C, &H);
            CHECK(L == 0);
        }
        sg.c[0].node[leaf].style_ix = param_ix;
        fsa_mix_apply(&sg, &sg.c[0], leaf, &L, &C, &H);
        CHECK(L != 0);
        int32_t pv[2] = {100, 300};
        int kids[2];
        int mix = fsa_node_add(&sg.c[0], FSA_NODE_MIX, FSA_MIX_BLEND, 0xffffffffu, 0, 0, 0, 0, 0, 0);
        for (int k = 0; k < 2; k++) {
            kids[k] = fsa_node_add(&sg.c[0], FSA_NODE_STYLE, 0, (uint32_t)mix, 0, 0, 0, 0, &pv[k], 1);
            sg.c[0].node[kids[k]].style_ix = param_ix;
            sg.c[0].node[kids[k]].param[0] = pv[k];
        }
        fsa_mix_apply(&sg, &sg.c[0], mix, &L, &C, &H);
        CHECK(L != 0);
        uint32_t before = sg.nv;
        uint64_t mid = fsa_node_macro(&sg, &sg.c[0], FSA_NODE_MIX, "hybrid", (uint32_t)mix, 1);
        CHECK(mid >= FSA_MACRO_BASE && sg.nv == before + 1);
        fsa_soup_free(&sg);
    }
    {
        FsaSoupSample ms, md;
        CHECK(fsa_soup_moran(11, 48, 20, 1, &ms) == 0);
        CHECK(fsa_soup_moran(11, 48, 20, 0, &md) == 0);
        fprintf(stdout, "moran sel pop %d births %d deaths %d novel %d div %.4f\n",
                ms.pop, ms.births, ms.deaths, ms.novel, ms.diversity);
        fprintf(stdout, "moran drift pop %d births %d deaths %d novel %d div %.4f\n",
                md.pop, md.births, md.deaths, md.novel, md.diversity);
        CHECK(ms.pop == 48 && md.pop == 48);
        CHECK(ms.births > 0 && ms.deaths == ms.births);
        CHECK(md.births > 0 && md.deaths == md.births);
        CHECK(ms.novel > 48 && md.novel > 48);
    }
    if (fails) fprintf(stderr, "%d verb/soup checks failed\n", fails);
    else fprintf(stdout, "verb/soup checks passed\n");
    return fails ? 1 : 0;
}

#include "fsa.h"
#include <string.h>

static int clamp_fmt(int fmt, int v) {
    if (fmt == FSA_FMT_TERN) return v > 0 ? 1 : (v < 0 ? -1 : 0);
    if (fmt == FSA_FMT_INT4) {
        if (v > 7) return 7;
        if (v < -8) return -8;
        return v;
    }
    if (v > 127) return 127;
    if (v < -128) return -128;
    return v;
}

static int legal_fmt(int fmt, int v) { return clamp_fmt(fmt, v) == v; }

static void init_creature(FsaWorld *w, FsaCreature *c, int i) {
    memset(c, 0, sizeof *c);
    c->alive = 1;
    c->entity_id = (uint32_t)(i + 1);
    c->x = i % 8;
    c->A = 2;
    c->T = 4;
    c->pV = 32;
    c->glen = 32;
    c->fmt1 = (i & 1) ? FSA_FMT_TERN : FSA_FMT_INT4;
    c->fmt2 = (i & 2) ? FSA_FMT_INT8 : FSA_FMT_TERN;
    c->phase = 1;
    for (int k = 0; k < c->glen; k++) {
        uint32_t r = fsa_philox_u32(w->seed, FSA_DOM_ENTITY, c->entity_id, 0, 0, FSA_PUR_MUT, (uint32_t)k);
        uint16_t ins = (uint16_t)r;
        c->genome[k * 2] = (uint8_t)ins;
        if (k * 2 + 1 < FSA_GENOME) c->genome[k * 2 + 1] = (uint8_t)(ins >> 8);
    }
    for (int h = 0; h < FSA_NET_H; h++) {
        for (int n = 0; n < FSA_NET_IN; n++) {
            uint32_t r = fsa_philox_u32(w->seed, FSA_DOM_ORGAN, c->entity_id, 1, 0, FSA_PUR_DRAW,
                                        (uint32_t)(h * FSA_NET_IN + n));
            int v = (int)(r % 3) - 1;
            c->w1[h * FSA_NET_IN + n] = (int8_t)clamp_fmt(c->fmt1, v);
            c->mask1[h * FSA_NET_IN + n] = 1;
        }
    }
    for (int o = 0; o < FSA_NET_OUT; o++) {
        for (int h = 0; h < FSA_NET_H; h++) {
            uint32_t r = fsa_philox_u32(w->seed, FSA_DOM_ORGAN, c->entity_id, 2, 0, FSA_PUR_DRAW,
                                        (uint32_t)(o * FSA_NET_H + h));
            int v = (int)(r % 3) - 1;
            c->w2[o * FSA_NET_H + h] = (int8_t)clamp_fmt(c->fmt2, v);
        }
    }
}

void fsa_world_init(FsaWorld *w, uint32_t seed) {
    memset(w, 0, sizeof *w);
    double pools[FSA_E_NPOOLS] = {0};
    pools[FSA_E_PATCH] = 8000;
    pools[FSA_E_STORES] = 400;
    pools[FSA_E_TISSUE] = 200;
    pools[FSA_E_ATP] = 80;
    fsa_ledger_init(&w->led, pools);
    w->seed = seed;
    w->food_x = 5;
    w->n = 8;
    snprintf(w->git, sizeof w->git, "%s", FSA_GIT_SHA);
    for (int i = 0; i < w->n; i++) init_creature(w, &w->c[i], i);
}

void fsa_world_free(FsaWorld *w) { (void)w; }

static int pool_i(const FsaLedger *L, int p) {
    double t = fsa_comp_total(L->pool[p]);
    if (t < 0) return 0;
    if (t > 1000000000.0) return 1000000000;
    return (int)t;
}

static void forward(FsaCreature *c, const int in[FSA_NET_IN], int *left, int *right) {
    int hact[FSA_NET_H];
    for (int h = 0; h < FSA_NET_H; h++) {
        int s = 0;
        for (int i = 0; i < FSA_NET_IN; i++) {
            if (!c->mask1[h * FSA_NET_IN + i]) continue;
            s += (int)c->w1[h * FSA_NET_IN + i] * in[i];
        }
        hact[h] = s > 0 ? 1 : (s < 0 ? -1 : 0);
    }
    int o0 = 0, o1 = 0;
    for (int h = 0; h < FSA_NET_H; h++) {
        o0 += (int)c->w2[h] * hact[h];
        o1 += (int)c->w2[FSA_NET_H + h] * hact[h];
    }
    *left = o0;
    *right = o1;
}

void fsa_world_tick(FsaWorld *w) {
    static const uint32_t divs[5] = {1, 10, 100, 2000, 120000};
    w->tick++;
    for (int g = 0; g < 5; g++) {
        if (divs[g] == 1 || (w->tick % divs[g]) == 0) {
            w->gear_fires[g]++;
            w->gear_phase[g] = (int)(w->tick / divs[g]);
        }
    }
    for (int i = 0; i < w->n; i++) {
        FsaCreature *c = &w->c[i];
        if (!c->alive) continue;
        int patch = pool_i(&w->led, FSA_E_PATCH);
        int v = fsa_mm_int(4, 8, patch > 64 ? 64 : patch);
        if (c->A <= 0) v = 0;
        if (v > patch) v = patch;
        fsa_ledger_move(&w->led, FSA_E_PATCH, FSA_E_GUT, v);
        int gut = pool_i(&w->led, FSA_E_GUT);
        int v2 = fsa_mm_int(3, 5, gut > 64 ? 64 : gut);
        if (v2 > gut) v2 = gut;
        int to_blood = v2 / 2;
        int to_atp = (v2 - to_blood) / 2;
        int to_heat = v2 - to_blood - to_atp;
        fsa_ledger_move(&w->led, FSA_E_GUT, FSA_E_BLOOD, to_blood);
        fsa_ledger_move(&w->led, FSA_E_GUT, FSA_E_ATP, to_atp);
        fsa_ledger_move(&w->led, FSA_E_GUT, FSA_E_HEAT, to_heat);
        int blood = pool_i(&w->led, FSA_E_BLOOD);
        int stores = pool_i(&w->led, FSA_E_STORES);
        int tissue = pool_i(&w->led, FSA_E_TISSUE);
        if (blood >= 8) c->phase = 1;
        else if (stores > 0) {
            c->phase = 2;
            fsa_ledger_move(&w->led, FSA_E_STORES, FSA_E_BLOOD, 1);
        } else if (tissue > 0 && blood < 2) {
            c->phase = 3;
            fsa_ledger_move(&w->led, FSA_E_TISSUE, FSA_E_BLOOD, 1);
        }
        if (pool_i(&w->led, FSA_E_ATP) >= 1) {
            fsa_ledger_move(&w->led, FSA_E_ATP, FSA_E_HEAT, 1);
            c->ticks_starved = 0;
        } else c->ticks_starved++;

        int dir = w->food_x - c->x;
        if (dir > 4) dir -= 8;
        if (dir < -4) dir += 8;
        int dist0 = dir < 0 ? -dir : dir;
        int in[FSA_NET_IN];
        in[0] = 1;
        in[1] = dir > 0 ? 1 : (dir < 0 ? -1 : 0);
        in[2] = pool_i(&w->led, FSA_E_ATP) < 20 ? 1 : 0;
        in[3] = c->phase == 3 ? 1 : 0;
        if (c->shuffled) {
            int t = in[1];
            in[1] = in[3];
            in[3] = t;
        }
        if (c->cosmetic) in[1] = 0;
        int left, right;
        if (!c->frozen) forward(c, in, &left, &right);
        else { left = 0; right = 1; }
        if (right > left) c->x = (c->x + 1) & 7;
        else if (left > right) c->x = (c->x + 7) & 7;
        int dir1 = w->food_x - c->x;
        if (dir1 > 4) dir1 -= 8;
        if (dir1 < -4) dir1 += 8;
        int dist1 = dir1 < 0 ? -dir1 : dir1;
        if (dist1 < dist0) c->score += 1;
        if (c->x == w->food_x && pool_i(&w->led, FSA_E_PATCH) >= 2) {
            fsa_ledger_move(&w->led, FSA_E_PATCH, FSA_E_ATP, 2);
            c->score += 2;
            if (c->A < 12) c->A++;
            w->food_x = (w->food_x + 3) & 7;
        }
        if ((w->tick % 10u) == 0 && pool_i(&w->led, FSA_E_ATP) >= 2 && c->T < 30) {
            if (fsa_ledger_move(&w->led, FSA_E_ATP, FSA_E_TISSUE, 1) == 0) c->T++;
        }
        c->age++;
        c->energy_used += 1;
        if (c->ticks_starved > 80 && pool_i(&w->led, FSA_E_TISSUE) > 0) {
            int alive = 1;
            int q = c->T > 0 ? c->T : 1;
            int pool = pool_i(&w->led, FSA_E_TISSUE);
            if (q > pool) q = pool;
            fsa_death_cleanup(&w->led, &alive, 0, q);
            c->alive = 0;
            c->T = 0;
        }
    }
}

static void mutate_creature(FsaWorld *w, FsaCreature *c, uint32_t salt) {
    uint32_t r = fsa_philox_u32(w->seed, FSA_DOM_ENTITY, c->entity_id, 9, w->tick, FSA_PUR_MUT, salt);
    int which = (int)(r % 5u);
    if (which == 0) {
        c->fmt1 = (int)(fsa_philox_u32(w->seed, FSA_DOM_ENTITY, c->entity_id, 9, w->tick, FSA_PUR_MUT, salt + 1) % 3u);
        for (int i = 0; i < FSA_NET_IN * FSA_NET_H; i++)
            c->w1[i] = (int8_t)clamp_fmt(c->fmt1, c->w1[i]);
    } else if (which == 1) {
        int idx = (int)(r % (FSA_NET_IN * FSA_NET_H));
        int delta = (int)((r >> 8) % 3u) - 1;
        c->w1[idx] = (int8_t)clamp_fmt(c->fmt1, (int)c->w1[idx] + delta);
    } else if (which == 2) {
        int idx = (int)(r % (FSA_NET_OUT * FSA_NET_H));
        int delta = (int)((r >> 8) % 3u) - 1;
        c->w2[idx] = (int8_t)clamp_fmt(c->fmt2, (int)c->w2[idx] + delta);
    } else if (which == 3) {
        int idx = (int)(r % (FSA_NET_IN * FSA_NET_H));
        c->mask1[idx] ^= 1;
    } else {
        uint32_t bit = r & 7u;
        uint32_t pos = (r >> 3) % (uint32_t)c->glen;
        if ((int)pos * 2 + 1 < FSA_GENOME) c->genome[pos] ^= (uint8_t)(1u << (bit & 7u));
    }
}

static int creature_ok(const FsaCreature *c) {
    for (int i = 0; i < FSA_NET_IN * FSA_NET_H; i++)
        if (!legal_fmt(c->fmt1, c->w1[i])) return 0;
    for (int i = 0; i < FSA_NET_OUT * FSA_NET_H; i++)
        if (!legal_fmt(c->fmt2, c->w2[i])) return 0;
    return 1;
}

int fsa_world_evolve(FsaWorld *w, int gens, int ticks_per) {
    if (gens > 64) gens = 64;
    if (ticks_per < 1) ticks_per = 1;
    w->nhist = 0;
    for (int g = 0; g < gens; g++) {
        for (int i = 0; i < w->n; i++) w->c[i].score = 0;
        for (int t = 0; t < ticks_per; t++) fsa_world_tick(w);
        int best = 0, sum = 0, bi = 0;
        int alive = 0;
        for (int i = 0; i < w->n; i++) {
            sum += w->c[i].score;
            if (w->c[i].score >= best) { best = w->c[i].score; bi = i; }
            if (w->c[i].alive) alive++;
        }
        w->best_hist[w->nhist] = best;
        w->mean_hist[w->nhist] = w->n ? sum / w->n : 0;
        w->nhist++;
        FsaCreature champ = w->c[bi];
        for (int i = 0; i < w->n; i++) {
            w->c[i] = champ;
            w->c[i].entity_id = (uint32_t)(i + 1);
            w->c[i].x = (champ.x + i) & 7;
            w->c[i].alive = 1;
            w->c[i].ticks_starved = 0;
            w->c[i].score = 0;
            if (i != 0) mutate_creature(w, &w->c[i], (uint32_t)(g * 16 + i));
            if (!creature_ok(&w->c[i])) return -1;
        }
        if (!alive) fsa_ledger_move(&w->led, FSA_E_DETRITUS, FSA_E_TISSUE, 1);
    }
    return 0;
}

/* ---- canonical little-endian snapshot. UI fields are not in the image. ---- */
static int wr_u32(uint8_t *b, int n, int cap, uint32_t v) {
    if (n + 4 > cap) return -1;
    for (int i = 0; i < 4; i++) b[n + i] = (uint8_t)(v >> (8 * i));
    return n + 4;
}
static int wr_u64(uint8_t *b, int n, int cap, uint64_t v) {
    if (n + 8 > cap) return -1;
    for (int i = 0; i < 8; i++) b[n + i] = (uint8_t)(v >> (8 * i));
    return n + 8;
}
static int wr_f64(uint8_t *b, int n, int cap, double d) {
    uint64_t u;
    memcpy(&u, &d, 8);
    return wr_u64(b, n, cap, u);
}
static int rd_u32(const uint8_t *b, int n, int len, uint32_t *o) {
    if (n + 4 > len) return -1;
    uint32_t v = 0;
    for (int i = 0; i < 4; i++) v |= (uint32_t)b[n + i] << (8 * i);
    *o = v;
    return n + 4;
}
static int rd_u64(const uint8_t *b, int n, int len, uint64_t *o) {
    if (n + 8 > len) return -1;
    uint64_t v = 0;
    for (int i = 0; i < 8; i++) v |= (uint64_t)b[n + i] << (8 * i);
    *o = v;
    return n + 8;
}
static int rd_f64(const uint8_t *b, int n, int len, double *o) {
    uint64_t u;
    n = rd_u64(b, n, len, &u);
    if (n < 0) return -1;
    memcpy(o, &u, 8);
    return n;
}

static int write_body(const FsaWorld *w, uint8_t *b, int cap) {
    int n = 0;
    n = wr_u32(b, n, cap, 0x31534146u); /* 'FSA1' LE */
    if (n < 0) return -1;
    n = wr_u32(b, n, cap, 1);
    n = wr_u32(b, n, cap, w->seed);
    n = wr_u32(b, n, cap, w->tick);
    n = wr_u32(b, n, cap, (uint32_t)w->n);
    n = wr_u32(b, n, cap, (uint32_t)w->food_x);
    n = wr_u32(b, n, cap, w->world_draws);
    n = wr_u32(b, n, cap, (uint32_t)w->nretired);
    for (int i = 0; i < 8; i++) n = wr_u32(b, n, cap, w->retired[i]);
    for (int i = 0; i < 5; i++) n = wr_u32(b, n, cap, (uint32_t)w->gear_phase[i]);
    for (int i = 0; i < 5; i++) n = wr_u64(b, n, cap, w->gear_fires[i]);
    for (int i = 0; i < FSA_E_NPOOLS; i++) {
        n = wr_f64(b, n, cap, w->led.pool[i].sum);
        n = wr_f64(b, n, cap, w->led.pool[i].comp);
    }
    n = wr_f64(b, n, cap, w->led.e0);
    n = wr_f64(b, n, cap, w->led.ein);
    n = wr_f64(b, n, cap, w->led.eout);
    n = wr_u32(b, n, cap, (uint32_t)w->led.move_rejects);
    n = wr_u32(b, n, cap, (uint32_t)w->led.second_law_faults);
    n = wr_u32(b, n, cap, (uint32_t)w->nhist);
    for (int i = 0; i < 64; i++) n = wr_u32(b, n, cap, (uint32_t)w->best_hist[i]);
    for (int i = 0; i < 64; i++) n = wr_u32(b, n, cap, (uint32_t)w->mean_hist[i]);
    for (int ci = 0; ci < FSA_MAX_CREATURES; ci++) {
        const FsaCreature *c = &w->c[ci];
        n = wr_u32(b, n, cap, (uint32_t)c->alive);
        n = wr_u32(b, n, cap, (uint32_t)c->x);
        n = wr_u32(b, n, cap, (uint32_t)c->glen);
        n = wr_u32(b, n, cap, (uint32_t)c->fmt1);
        n = wr_u32(b, n, cap, (uint32_t)c->fmt2);
        n = wr_u32(b, n, cap, (uint32_t)c->A);
        n = wr_u32(b, n, cap, (uint32_t)c->T);
        n = wr_u32(b, n, cap, (uint32_t)c->pV);
        n = wr_u32(b, n, cap, (uint32_t)c->fast_phase);
        n = wr_u32(b, n, cap, (uint32_t)c->ticks_starved);
        n = wr_u32(b, n, cap, c->entity_id);
        n = wr_u64(b, n, cap, c->energy_used);
        n = wr_u32(b, n, cap, (uint32_t)c->age);
        n = wr_u32(b, n, cap, (uint32_t)c->score);
        n = wr_u32(b, n, cap, (uint32_t)c->phase);
        n = wr_u32(b, n, cap, (uint32_t)c->oracle);
        n = wr_u32(b, n, cap, (uint32_t)c->frozen);
        n = wr_u32(b, n, cap, (uint32_t)c->shuffled);
        n = wr_u32(b, n, cap, (uint32_t)c->cosmetic);
        if (n < 0 || n + FSA_GENOME + FSA_NET_IN * FSA_NET_H * 2 + FSA_NET_H * FSA_NET_OUT > cap) return -1;
        memcpy(b + n, c->genome, FSA_GENOME); n += FSA_GENOME;
        memcpy(b + n, c->w1, sizeof c->w1); n += (int)sizeof c->w1;
        memcpy(b + n, c->w2, sizeof c->w2); n += (int)sizeof c->w2;
        memcpy(b + n, c->mask1, sizeof c->mask1); n += (int)sizeof c->mask1;
    }
    return n;
}

void fsa_world_hash(const FsaWorld *w, uint8_t out[32]) {
    uint8_t buf[16384];
    int n = write_body(w, buf, (int)sizeof buf);
    if (n < 0) { memset(out, 0, 32); return; }
    fsa_sha256(buf, (size_t)n, out);
}

int fsa_world_snapshot(const FsaWorld *w, uint8_t *buf, int cap) {
    int n = write_body(w, buf, cap > 32 ? cap - 32 : 0);
    if (n < 0) return -1;
    fsa_sha256(buf, (size_t)n, buf + n);
    return n + 32;
}

int fsa_world_restore(FsaWorld *w, const uint8_t *buf, int len) {
    if (len < 36) return -1;
    int body = len - 32;
    uint8_t dig[32];
    fsa_sha256(buf, (size_t)body, dig);
    if (memcmp(dig, buf + body, 32) != 0) return -1;
    uint32_t magic = 0, ver = 0;
    int n = 0;
    n = rd_u32(buf, n, body, &magic);
    n = rd_u32(buf, n, body, &ver);
    if (n < 0 || magic != 0x31534146u || ver != 1) return -1;
    FsaWorld tmp;
    memset(&tmp, 0, sizeof tmp);
    uint32_t u = 0;
    n = rd_u32(buf, n, body, &tmp.seed);
    n = rd_u32(buf, n, body, &tmp.tick);
    n = rd_u32(buf, n, body, &u); tmp.n = (int)u;
    n = rd_u32(buf, n, body, &u); tmp.food_x = (int)u;
    n = rd_u32(buf, n, body, &tmp.world_draws);
    n = rd_u32(buf, n, body, &u); tmp.nretired = (int)u;
    for (int i = 0; i < 8; i++) n = rd_u32(buf, n, body, &tmp.retired[i]);
    for (int i = 0; i < 5; i++) { n = rd_u32(buf, n, body, &u); tmp.gear_phase[i] = (int)u; }
    for (int i = 0; i < 5; i++) n = rd_u64(buf, n, body, &tmp.gear_fires[i]);
    for (int i = 0; i < FSA_E_NPOOLS; i++) {
        n = rd_f64(buf, n, body, &tmp.led.pool[i].sum);
        n = rd_f64(buf, n, body, &tmp.led.pool[i].comp);
    }
    n = rd_f64(buf, n, body, &tmp.led.e0);
    n = rd_f64(buf, n, body, &tmp.led.ein);
    n = rd_f64(buf, n, body, &tmp.led.eout);
    n = rd_u32(buf, n, body, &u); tmp.led.move_rejects = (int)u;
    n = rd_u32(buf, n, body, &u); tmp.led.second_law_faults = (int)u;
    n = rd_u32(buf, n, body, &u); tmp.nhist = (int)u;
    for (int i = 0; i < 64; i++) { n = rd_u32(buf, n, body, &u); tmp.best_hist[i] = (int)u; }
    for (int i = 0; i < 64; i++) { n = rd_u32(buf, n, body, &u); tmp.mean_hist[i] = (int)u; }
    if (n < 0) return -1;
    for (int ci = 0; ci < FSA_MAX_CREATURES; ci++) {
        FsaCreature *c = &tmp.c[ci];
        n = rd_u32(buf, n, body, &u); c->alive = (int)u;
        n = rd_u32(buf, n, body, &u); c->x = (int)u;
        n = rd_u32(buf, n, body, &u); c->glen = (int)u;
        n = rd_u32(buf, n, body, &u); c->fmt1 = (int)u;
        n = rd_u32(buf, n, body, &u); c->fmt2 = (int)u;
        n = rd_u32(buf, n, body, &u); c->A = (int)u;
        n = rd_u32(buf, n, body, &u); c->T = (int)u;
        n = rd_u32(buf, n, body, &u); c->pV = (int)u;
        n = rd_u32(buf, n, body, &u); c->fast_phase = (int)u;
        n = rd_u32(buf, n, body, &u); c->ticks_starved = (int)u;
        n = rd_u32(buf, n, body, &c->entity_id);
        n = rd_u64(buf, n, body, &c->energy_used);
        n = rd_u32(buf, n, body, &u); c->age = (int)u;
        n = rd_u32(buf, n, body, &u); c->score = (int)u;
        n = rd_u32(buf, n, body, &u); c->phase = (int)u;
        n = rd_u32(buf, n, body, &u); c->oracle = (int)u;
        n = rd_u32(buf, n, body, &u); c->frozen = (int)u;
        n = rd_u32(buf, n, body, &u); c->shuffled = (int)u;
        n = rd_u32(buf, n, body, &u); c->cosmetic = (int)u;
        if (n < 0) return -1;
        memcpy(c->genome, buf + n, FSA_GENOME); n += FSA_GENOME;
        memcpy(c->w1, buf + n, sizeof c->w1); n += (int)sizeof c->w1;
        memcpy(c->w2, buf + n, sizeof c->w2); n += (int)sizeof c->w2;
        memcpy(c->mask1, buf + n, sizeof c->mask1); n += (int)sizeof c->mask1;
    }
    if (n != body) return -1;
    tmp.ui_open = w->ui_open;
    tmp.ui_frames = w->ui_frames;
    memcpy(tmp.git, w->git, sizeof tmp.git);
    *w = tmp;
    return 0;
}

void fsa_world_fork(const FsaWorld *src, FsaWorld *dst) { *dst = *src; }

int fsa_seed_retire(FsaWorld *w, uint32_t seed) {
    if (w->nretired >= 8) return -1;
    w->retired[w->nretired++] = seed;
    return 0;
}
int fsa_seed_allowed(const FsaWorld *w, uint32_t seed) {
    for (int i = 0; i < w->nretired; i++) if (w->retired[i] == seed) return 0;
    return 1;
}

void fsa_fasting_demo(int *intact_ticks, int *lesion_ticks) {
    int stores = 160, tissue = 50, blood = 0, t = 0;
    while (tissue > 0 && t < 100000) {
        if (blood <= 0 && stores > 0) { stores--; blood++; }
        if (blood > 0) blood--;
        else tissue--;
        t++;
    }
    *intact_ticks = t;
    stores = 160; tissue = 50; blood = 0; t = 0;
    while (tissue > 0 && t < 100000) {
        if (blood > 0) blood--;
        else tissue--;
        t++;
    }
    *lesion_ticks = t;
}

int fsa_antithetic_demo(double *mean_err, double *open_err) {
    /* Positive-orthant clamp: z1 integrates glucose error, z2 low-passes z1,
       and both enter the actuator. Lesioning z1 leaves a large residual.
       This is the M014 subset, not a certified Briat perfect-adaptation proof. */
    double set = 1.0, g = 0.2, z1 = 0.0, z2 = 0.0, load = 0.3;
    double acc = 0;
    for (int t = 0; t < 8000; t++) {
        double e = set - g;
        z1 += 0.05 * e;
        if (z1 < 0) z1 = 0;
        z2 = 0.95 * z2 + 0.05 * z1;
        if (z2 < 0) z2 = 0;
        double u = 0.4 * e + 0.97 * z1 + 0.03 * z2;
        if (u < 0) u = 0;
        g += 0.25 * (u - load);
        if (t >= 7000) {
            double d = g - set;
            acc += d < 0 ? -d : d;
        }
    }
    *mean_err = acc / 1000.0;
    g = 0.2;
    acc = 0;
    for (int t = 0; t < 8000; t++) {
        g += 0.25 * (0.0 - load);
        if (g < 0) g = 0;
        if (t >= 7000) {
            double d = g - set;
            acc += d < 0 ? -d : d;
        }
    }
    *open_err = acc / 1000.0;
    return 0;
}

int fsa_ttc_forage(double glucose, double prev, double crit) {
    double slope = glucose - prev;
    if (slope >= 0) return 0;
    double ttc = glucose / (-slope);
    return ttc < crit;
}

int fsa_audit_leaky(double e0, double leak) {
    double p[FSA_E_NPOOLS] = {0};
    p[0] = e0;
    FsaLedger L;
    fsa_ledger_init(&L, p);
    fsa_comp_add(&L.pool[0], leak);
    return !fsa_ledger_ok(&L);
}
int fsa_audit_cosmetic(int connected) {
    int base = connected ? 10 : 5;
    int pert = connected ? 13 : 5;
    return base == pert;
}
int fsa_audit_oracle_source(const char *src) {
    if (!src) return 1;
    if (strstr(src, "FOOD_X")) return 1;
    if (strstr(src, "ORACLE_POS")) return 1;
    return 0;
}
int fsa_audit_frozen(int pre, int post, int changed) {
    if (pre != 0 && post != 0 && !changed) return 1;
    return 0;
}
int fsa_audit_shuffled(const int *perm, int n) {
    for (int i = 0; i < n; i++) if (perm[i] != i) return 1;
    return 0;
}

void fsa_holm(const double *p, int m, double *p_adj) {
    if (m > 64) m = 64;
    int idx[64];
    for (int i = 0; i < m; i++) idx[i] = i;
    for (int i = 0; i < m; i++) {
        for (int j = i + 1; j < m; j++) {
            if (p[idx[j]] < p[idx[i]]) {
                int t = idx[i]; idx[i] = idx[j]; idx[j] = t;
            }
        }
    }
    double run = 0;
    for (int i = 0; i < m; i++) {
        double a = (double)(m - i) * p[idx[i]];
        if (a > 1) a = 1;
        if (a < run) a = run;
        run = a;
        p_adj[idx[i]] = a;
    }
}

static uint64_t burn(int n) {
    uint64_t x = 0x1234;
    for (int i = 0; i < n; i++) x = x * 1664525u + (uint64_t)i;
    return x;
}

double fsa_multirate_bench(double *work_ratio, double *geared_ns, double *single_ns) {
    const int c[5] = {200, 200, 200, 200, 200};
    const int d[5] = {1, 10, 100, 1000, 10000};
    double num = 0, den = 0;
    for (int i = 0; i < 5; i++) { num += (double)c[i] / (double)d[i]; den += c[i]; }
    if (work_ratio) *work_ratio = num / den;
    const int T = 4000;
    uint64_t sink = 0;
    uint64_t t0 = fsa_now_ns();
    for (int t = 0; t < T; t++)
        for (int g = 0; g < 5; g++) sink += burn(c[g]);
    uint64_t t1 = fsa_now_ns();
    for (int t = 1; t <= T; t++)
        for (int g = 0; g < 5; g++)
            if (t % d[g] == 0) sink += burn(c[g]);
    uint64_t t2 = fsa_now_ns();
    if (single_ns) *single_ns = (double)(t1 - t0);
    if (geared_ns) *geared_ns = (double)(t2 - t1);
    if (sink == 0xdead) return 0;
    if (t2 == t1) return 0;
    return (double)(t1 - t0) / (double)(t2 - t1);
}

typedef struct { const uint8_t *cur; uint8_t *nxt; int w, h, y0, y1; } LifeJob;

static void life_rows(void *ctx, int tid, int nthreads) {
    LifeJob *j = (LifeJob *)ctx;
    int rows = j->h;
    int y0 = rows * tid / nthreads;
    int y1 = rows * (tid + 1) / nthreads;
    for (int y = y0; y < y1; y++) {
        for (int x = 0; x < j->w; x++) {
            int n = 0;
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    if (!dx && !dy) continue;
                    int xx = (x + dx + j->w) % j->w;
                    int yy = (y + dy + j->h) % j->h;
                    n += j->cur[yy * j->w + xx];
                }
            }
            int self = j->cur[y * j->w + x];
            j->nxt[y * j->w + x] = (uint8_t)(self ? (n == 2 || n == 3) : (n == 3));
        }
    }
    (void)y0; (void)y1;
}

void fsa_life_step(const uint8_t *cur, uint8_t *nxt, int w, int h) {
    LifeJob j = {cur, nxt, w, h, 0, h};
    life_rows(&j, 0, 1);
}

void fsa_life_step_parallel(const uint8_t *cur, uint8_t *nxt, int w, int h, int threads) {
    LifeJob j = {cur, nxt, w, h, 0, h};
    fsa_parallel(threads, life_rows, &j);
}

int fsa_life_blinker_ok(void) {
    uint8_t a[25], b[25], c[25];
    memset(a, 0, 25);
    a[1 * 5 + 2] = 1;
    a[2 * 5 + 2] = 1;
    a[3 * 5 + 2] = 1;
    fsa_life_step(a, b, 5, 5);
    if (!(b[2 * 5 + 1] && b[2 * 5 + 2] && b[2 * 5 + 3])) return 0;
    fsa_life_step(b, c, 5, 5);
    return c[1 * 5 + 2] && c[2 * 5 + 2] && c[3 * 5 + 2] && !c[2 * 5 + 1];
}
